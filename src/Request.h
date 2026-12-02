// Request.h - one service request
#ifndef REQUEST_H
#define REQUEST_H

struct Request {
    int requestId;   // shown as R1, R2, ...
    int assetId;     // which asset needs service
    int urgency;     // 1 (lowest) to 5 (highest)
    int arrival;     // arrival order: smaller = arrived earlier
};

#endif
