#include "WordWrapLabel.h"

#include <catch2/catch_all.hpp>

#include <QApplication>
#include <QMouseEvent>
#include <QWidget>

#include <optional>

namespace
{

const QString LINK_URL = QString::fromLatin1("https://mega.io/unit-test");

class WordWrapLabelFixture
{
protected:
    WordWrapLabelFixture():
        mParent(),
        mLabel(&mParent)
    {
        mParent.resize(400, 80);
        mLabel.setGeometry(0, 0, 400, 80);
        mParent.show();

        // Otherwise onLinkActivated() hands the URL straight to Utilities::openUrl()
        // and a real browser opens in the middle of the test run.
        mLabel.setAutoManageUrl(false);
        mLabel.setTextFormat(Qt::RichText);
    }

    void setLinkText()
    {
        mLabel.setText(QString::fromLatin1("<a href=\"%1\">click me</a>").arg(LINK_URL));
    }

    // First viewport point that resolves to an anchor. Probing beats computing the
    // layout geometry: it stays right whatever font or margin the platform picks.
    std::optional<QPoint> findAnchorPos() const
    {
        const QSize size = mLabel.viewport()->size();
        for (int y = 0; y < size.height(); ++y)
        {
            for (int x = 0; x < size.width(); ++x)
            {
                const QPoint pos(x, y);
                if (!mLabel.anchorAt(pos).isEmpty())
                {
                    return pos;
                }
            }
        }
        return std::nullopt;
    }

    // A left-button click delivered the way Qt delivers one to a QAbstractScrollArea:
    // to the viewport, whose viewportEvent() forwards it to the scroll area's own
    // mousePressEvent()/mouseReleaseEvent().
    void click(const QPoint& pos)
    {
        sendMouseEvent(QEvent::MouseButtonPress, pos, Qt::LeftButton);
        sendMouseEvent(QEvent::MouseButtonRelease, pos, Qt::NoButton);
    }

    void sendMouseEvent(QEvent::Type type, const QPoint& pos, Qt::MouseButtons buttonsHeld)
    {
        QMouseEvent event(type,
                          QPointF(pos),
                          mLabel.viewport()->mapToGlobal(QPointF(pos)),
                          Qt::LeftButton,
                          buttonsHeld,
                          Qt::NoModifier);
        QApplication::sendEvent(mLabel.viewport(), &event);
    }

    QWidget mParent;
    WordWrapLabel mLabel;
};

}

TEST_CASE_METHOD(WordWrapLabelFixture, "WordWrapLabel activates the link under the cursor")
{
    setLinkText();

    QUrl clicked;
    QObject::connect(&mLabel,
                     &WordWrapLabel::anchorClicked,
                     [&clicked](const QUrl& url)
                     {
                         clicked = url;
                     });

    const auto anchorPos = findAnchorPos();
    REQUIRE(anchorPos.has_value());

    click(anchorPos.value());

    // mouseReleaseEvent() forwards to QTextBrowser::mousePressEvent(), which reads as a
    // press/release mix-up but is not one: QTextEdit hands the event object to
    // QWidgetTextControl::processEvent(), which dispatches on event->type(). The release
    // path therefore runs and anchorClicked fires whichever wrapper it entered through.
    // This test pins that down, so anyone "fixing" the odd-looking call has to keep it true.
    REQUIRE(clicked == QUrl(LINK_URL));
}
