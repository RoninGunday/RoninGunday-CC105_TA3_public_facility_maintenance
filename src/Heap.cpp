// Heap.cpp
#include "Heap.h"
#include <utility>

using namespace std;

RequestHeap::RequestHeap() : nextRequestId(1), nextArrival(1) {}

Request RequestHeap::makeRequest(int assetId, int urgency) {
    Request r;
    r.requestId = nextRequestId++;
    r.assetId = assetId;
    r.urgency = urgency;
    r.arrival = nextArrival++;
    return r;
}

// Urgency is the first key, arrival order is the second key.
bool RequestHeap::higherPriority(const Request& a, const Request& b) const {
    if (a.urgency != b.urgency) return a.urgency > b.urgency;
    return a.arrival < b.arrival;
}

void RequestHeap::siftUp(size_t index) {
    while (index > 0) {
        size_t parent = (index - 1) / 2;
        if (higherPriority(data[index], data[parent])) {
            swap(data[index], data[parent]);
            index = parent;
        } else {
            break;
        }
    }
}

void RequestHeap::siftDown(size_t index) {
    size_t n = data.size();
    while (true) {
        size_t left = 2 * index + 1;
        size_t right = 2 * index + 2;
        size_t best = index;
        if (left < n && higherPriority(data[left], data[best])) best = left;
        if (right < n && higherPriority(data[right], data[best])) best = right;
        if (best == index) break;
        swap(data[index], data[best]);
        index = best;
    }
}

void RequestHeap::push(const Request& r) {
    data.push_back(r);
    siftUp(data.size() - 1);
}

const Request& RequestHeap::peek() const { return data[0]; }

Request RequestHeap::pop() {
    Request top = data[0];
    data[0] = data.back();
    data.pop_back();
    if (!data.empty()) siftDown(0);
    return top;
}

bool RequestHeap::isEmpty() const { return data.empty(); }

int RequestHeap::size() const { return (int)data.size(); }

// Copies the heap and pops the copy, so the real heap is not changed.
vector<Request> RequestHeap::sortedCopy() const {
    RequestHeap temp = *this;
    vector<Request> result;
    while (!temp.isEmpty()) result.push_back(temp.pop());
    return result;
}
