#ifndef WRAPPEDNODE_H
#define WRAPPEDNODE_H

#include "megaapi.h"

#include <QMetaType>
#include <QQueue>

#include <memory>

// This class encapsulates a MEGA node and adds useful information, like the origin
// of the transfer.
class WrappedNode
{
public:
    // Enum used to record origin of transfer
    enum TransferOrigin
    {
        FROM_UNKNOWN = 0,
        FROM_APP = 1,
        FROM_WEBSERVER = 2,
        FROM_LINK = 3,
    };

    // Constructor with origin and pointer to MEGA node. Default to unknown/nullptr
    // @param undelete Indicates a special request for a node that has been completely deleted
    // (even from Rubbish Bin); allowed only for accounts with PRO level
    WrappedNode(TransferOrigin from = WrappedNode::TransferOrigin::FROM_UNKNOWN,
                mega::MegaNode* node = nullptr,
                bool undelete = false);

    WrappedNode(TransferOrigin from = WrappedNode::TransferOrigin::FROM_UNKNOWN,
                std::shared_ptr<mega::MegaNode> node = nullptr,
                bool undelete = false);

    // Destructor
    ~WrappedNode() {}

    // Get the transfer origin
    WrappedNode::TransferOrigin getTransferOrigin() const
    {
        return mTransfersFrom;
    }

    // Get the wrapped MEGA node pointer
    mega::MegaNode* getMegaNode() const
    {
        return mNode.get();
    }

    bool getUndelete() const
    {
        return mUndelete;
    }

private:
    // Keep track of transfer origin
    WrappedNode::TransferOrigin  mTransfersFrom;

    // Wrapped MEGA node
    std::shared_ptr<mega::MegaNode> mNode;

    bool mUndelete;
};

Q_DECLARE_METATYPE(QQueue<WrappedNode>)

#endif // WRAPPEDNODE_H
