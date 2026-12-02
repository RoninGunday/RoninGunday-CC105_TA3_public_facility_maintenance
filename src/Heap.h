// Heap.h - Binary max-heap of service requests
// Order: higher urgency first. If urgency is equal, earlier arrival first.
#ifndef HEAP_H
#define HEAP_H

#include <vector>
#include "Request.h"

class RequestHeap {
public:
    RequestHeap();

    Request makeRequest(int assetId, int urgency);  // assigns request ID + arrival
    void push(const Request& r);
    const Request& peek() const;                    // call only if not empty
    Request pop();                                  // call only if not empty
    bool isEmpty() const;
    int size() const;
    std::vector<Request> sortedCopy() const;        // dispatch order, heap unchanged

private:
    std::vector<Request> data;
    int nextRequestId;
    int nextArrival;

    bool higherPriority(const Request& a, const Request& b) const;
    void siftUp(size_t index);
    void siftDown(size_t index);
};

#endif
