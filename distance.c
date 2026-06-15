#include <stdio.h>
#include <stdlib.h>
#include "distance.h"

RowNode* distanceTable = NULL;

RowNode* createRow(int src) {
    RowNode* r = malloc(sizeof(RowNode));
    r->srcPincode = src;
    r->colHead = NULL;
    r->next = NULL;
    return r;
}

ColNode* createCol(int dest, int dist) {
    ColNode* c = malloc(sizeof(ColNode));
    c->destPincode = dest;
    c->distance = dist;
    c->next = NULL;
    return c;
}

RowNode* findRow(int src) {
    RowNode* r = distanceTable;
    while(r!=NULL) {
        if(r->srcPincode == src)
            return r;
        if (r->srcPincode > src)
            return NULL;
        r = r->next;
    }
    return NULL;
}

void addPincode(int src) {
    if (findRow(src))
        return;

    RowNode* newNode = createRow(src);

    if (distanceTable == NULL || src < distanceTable->srcPincode) {
        newNode->next = distanceTable;
        distanceTable = newNode;
        return;
    }

    RowNode* curr = distanceTable;
    while (curr->next!=NULL && curr->next->srcPincode < src) {
        curr = curr->next;
    }

    newNode->next = curr->next;
    curr->next = newNode;
}

void setDistance(int src, int dest, int dist) {
    addPincode(src);
    addPincode(dest);

    RowNode* r = findRow(src);
    ColNode* c = createCol(dest, dist);
    c->next = r->colHead;
    r->colHead = c;

    RowNode* r2 = findRow(dest);
    ColNode* c2 = createCol(src, dist);
    c2->next = r2->colHead;
    r2->colHead = c2;
}

int getDistance(int src, int dest) {
    RowNode* r = findRow(src);
    if(r==NULL)
        return -1;

    ColNode* c = r->colHead;
    while(c!=NULL) {
        if(c->destPincode == dest)
            return c->distance;
        c = c->next;
    }
    return -1;
}

void displayDistanceTable() {
    RowNode* r = distanceTable;

    while(r) {
        printf("\nFrom %d:\n", r->srcPincode);

        ColNode* c = r->colHead;
        while(c) {
            printf("  -> %d : %d km\n",
                   c->destPincode, c->distance);
            c = c->next;
        }

        r = r->next;
    }
}