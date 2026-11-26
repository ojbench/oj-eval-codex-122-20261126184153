#ifndef MEMO_HPP
#define MEMO_HPP

#include "event.h"
#include <iostream>

inline std::string CustomNotifyLateEvent::GetNotification(int n) const {
  const std::string standard = NotifyLateEvent::GetNotification(n);
  return standard + generator_(n);
}

class Memo {
 private:
  struct Node {
    const Event *event;
    Node *next;
    int notification;
  };

  struct Queue {
    Node *head = nullptr;
    Node *tail = nullptr;
  };

  int duration_;
  int time_ = 0;
  Queue *hours_;

  void Append(int time, Node *node) {
    node->next = nullptr;
    Queue &queue = hours_[time];
    if (queue.tail) {
      queue.tail->next = node;
    } else {
      queue.head = node;
    }
    queue.tail = node;
  }

 public:
  Memo() = delete;
  explicit Memo(int duration)
      : duration_(duration), hours_(new Queue[static_cast<std::size_t>(duration) + 1]) {}

  Memo(const Memo &) = delete;
  Memo &operator=(const Memo &) = delete;

  ~Memo() {
    for (int hour = 0; hour <= duration_; ++hour) {
      Node *node = hours_[hour].head;
      while (node) {
        Node *next = node->next;
        delete node;
        node = next;
      }
    }
    delete[] hours_;
  }

  void AddEvent(const Event *event) {
    int time = event->GetDeadline();
    if (const auto *before = dynamic_cast<const NotifyBeforeEvent *>(event)) {
      time = before->GetNotifyTime();
    }
    Append(time, new Node{event, nullptr, 0});
  }

  void Tick() {
    if (time_ >= duration_) return;
    Queue &queue = hours_[++time_];
    Node *node = queue.head;
    queue.head = queue.tail = nullptr;
    while (node) {
      Node *next = node->next;
      const Event *event = node->event;
      if (event->IsComplete()) {
        delete node;
        node = next;
        continue;
      }

      std::cout << event->GetNotification(node->notification) << '\n';
      long long next_time = 0;
      if (dynamic_cast<const NotifyBeforeEvent *>(event)) {
        if (node->notification == 0) next_time = event->GetDeadline();
      } else if (const auto *late = dynamic_cast<const NotifyLateEvent *>(event)) {
        next_time = static_cast<long long>(time_) + late->GetFrequency();
      }

      // Only nodes are owned here; the caller retains ownership of events.
      if (next_time > time_ && next_time <= duration_) {
        ++node->notification;
        Append(static_cast<int>(next_time), node);
      } else {
        delete node;
      }
      node = next;
    }
  }
};

#endif
