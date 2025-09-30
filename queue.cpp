/* 
queue.cpp

Author:

Short description of this file:
*/
#include <cstdlib> // NULL
#include "queue.h"

// constructor for an (initially) empty queue
Queue::Queue() {
  // Complete this function
  head_ = NULL;
  tail_ = NULL;
}

// destructor. releases resources. C++ will call it automatically.
Queue::~Queue() {
  // Complete this function
  LocItem* temp = head_;
  while(temp != NULL){
    LocItem* next = temp->next;
    delete temp;
    temp = next;
  }
}

// insert a new Location at the end/back of our list   
void Queue::add_to_back(Location loc) {
   // Complete this function
  LocItem* x = new LocItem;
  x->loc = loc;
  x->next = NULL;

  if (head_ == NULL){
    head_ = x;
    tail_ = x;
  }
  else {
    tail_->next = x;
    tail_ = x; 
  }
}

// return and "remove" the oldest Location not already extracted
// If the queue is empty, return a Location with row and col both set to -1
Location Queue::remove_from_front() {
  // Complete this function
  if (head_ == NULL){
    return Location{-1,-1};
  }
  LocItem* temp = head_;
  Location x = temp->loc;
  head_ = head_->next;
  if (head_ == NULL){
    tail_ = NULL;
  }
  delete temp;
  return x;
}

// is this Queue empty? (did we extract everything added?)
// this is complete, you don't need to change it.
bool Queue::is_empty() const {
  // Complete this function
  return (head_ == NULL);

}

