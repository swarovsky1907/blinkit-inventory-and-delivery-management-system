#ifndef DISTANCE_H
#define DISTANCE_H

typedef struct ColNode {
    int destPincode;
    int distance;
    struct ColNode* next;
} ColNode;

typedef struct RowNode {
    int srcPincode;
    ColNode* colHead;
    struct RowNode* next;
} RowNode;

void addPincode(int src);
void setDistance(int src, int dest, int dist);
int getDistance(int src, int dest);
void displayDistanceTable();

#endif
