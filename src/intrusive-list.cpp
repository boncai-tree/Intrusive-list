#include "intrusive-list.h"
using List = ct::intrusive::ListElementImpl;

List::ListElementImpl()
    : prev_(this)
    , next_(this) {}

List::ListElementImpl(const ListElementImpl& /*unused*/)
    : ListElementImpl() {}

List& List::operator=(const ListElementImpl& other) noexcept {
  if (this != &other) {
    unlink();
  }
  return *this;
}

List::ListElementImpl(ListElementImpl&& other) noexcept
    : prev_(other.prev_)
    , next_(other.next_) {
  if (other.only_one()) {
    prev_ = next_ = this;
  } else {
    other.prev_->next_ = this;
    other.next_->prev_ = this;
    other.next_ = other.prev_ = &other;
  }
}

List& List::operator=(ListElementImpl&& other) noexcept {
  if (this != &other) {
    unlink();
    if (!other.only_one()) {
      prev_ = other.prev_;
      next_ = other.next_;
      prev_->next_ = this;
      next_->prev_ = this;
      other.next_ = other.prev_ = &other;
    }
  }
  return *this;
}

List::~ListElementImpl() {
  unlink();
}

void List::unlink() {
  prev_->next_ = next_;
  next_->prev_ = prev_;
  prev_ = next_ = this;
}

bool List::only_one() const noexcept {
  return prev_ == next_ && next_ == this;
}
