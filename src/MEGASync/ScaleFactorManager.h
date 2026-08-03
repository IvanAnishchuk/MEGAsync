#ifndef SCALE_FACTOR_MANAGER_H
#define SCALE_FACTOR_MANAGER_H

#include <QList>
#include <QScreen>
#include <QString>
#include <QVector>

#include <vector>

struct ScreenInfo
{
    QString name;
    int availableWidthPixels;
    int availableHeightPixels;
    double dotsPerInch;
    double devicePixelRatio;

    QString toString() const
    {
        return name + QString::fromUtf8(", ") +
               QString::number(availableWidthPixels) + QString::fromUtf8(", ") +
               QString::number(availableHeightPixels) + QString::fromUtf8(", ") +
               QString::number(dotsPerInch) + QString::fromUtf8(", ") +
               QString::number(devicePixelRatio);
    }
};

enum class OsType{LINUX=0, WIN, MACOS};

using ScreensInfo = std::vector<ScreenInfo>;

/**
 * @brief The ScaleFactorManager class
 *
 * This class sets environment variables for the scaling factor. This needs to be done
 * before anything as QApplication uses those environment variables.
 * That's why it is used in main.cpp instead of MegaApplication, and that's also why
 * it is using its own QGuiApplication.
 */
class ScaleFactorManager
{
public:
    ScaleFactorManager(OsType osType);

    // isWayland is INJECTED rather than read from Platform::getInstance() inside
    // setScaleFactorEnvironmentVariable(). That call dereferenced a null singleton: this class is
    // constructed directly by the unit tests, which never create a Platform, and in a
    // RelWithDebInfo build (NDEBUG) getInstance()'s assert compiles away and it just returns
    // nullptr -> SIGSEGV. Upstream still has this crash (see ScaleFactorManager.cpp).
    //
    // The default is false, i.e. "X11", because it restores exactly what these tests asserted
    // before the Wayland branch existed. Do NOT flip it to true: on Wayland
    // setScaleFactorEnvironmentVariable() returns immediately, so every scaling expectation in
    // the suite would either fail or -- worse -- pass vacuously, having exercised nothing.
    ScaleFactorManager(OsType osType,
                       ScreensInfo screensInfo,
                       const QString& osName,
                       const QString& desktopName,
                       bool isWayland = false);
    void setScaleFactorEnvironmentVariable();
    QVector<QString> getLogMessages() const;

private:
    OsType mOsType;
    QString mOsName;
    ScreensInfo mScreensInfo;
    mutable QVector<QString> mLogMessages;
    std::vector<double> mCalculatedScales;
    QString mDesktopName;
    bool mIsWayland;

    bool checkEnvironmentVariables() const;
    bool computeScales();
    double computeScaleLinux(const ScreenInfo& screenInfo) const;
};
#endif
