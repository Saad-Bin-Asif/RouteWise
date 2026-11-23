#pragma once
#include "Records.h"
struct HistoryNode
{
    Parcel parcel;
    HistoryNode *next;
    HistoryNode(Parcel p);
};
class History
{
    HistoryNode *root;

public:
    History();
    void addInHistory(Parcel p);
    bool removeHistory(int trackingID);
    bool displayHistory()const;
    ~History();
};
