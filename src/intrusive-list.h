#pragma once

#include <cstddef>
#include <iterator>
#include <type_traits>
#include <utility>

namespace ct::intrusive {

class DefaultTag;

template <typename T, typename Tag>
class List;

template <typename ValueType, typename Tag, bool isConst>
class ListIterator;

class ListElementImpl {
public:
  ListElementImpl();
  ListElementImpl(const ListElementImpl&);
  ListElementImpl& operator=(const ListElementImpl&) noexcept;
  ListElementImpl(ListElementImpl&&) noexcept;
  ListElementImpl& operator=(ListElementImpl&&) noexcept;
  ~ListElementImpl();
  void unlink();
  bool only_one() const noexcept;

private:
  ListElementImpl* prev_;
  ListElementImpl* next_;

  template <typename T, typename Tag>
  friend class List;

  template <typename ValueType, typename Tag, bool isConst>
  friend class ListIterator;
};

template <typename Tag = DefaultTag>
class ListElement : public ListElementImpl {};

template <typename ValueType, typename Tag, bool isConst>
class ListIterator {
public:
  using iterator_category = std::bidirectional_iterator_tag;
  using value_type = ValueType;
  using difference_type = std::ptrdiff_t;
  using pointer = std::conditional_t<isConst, const ValueType*, ValueType*>;
  using reference = std::conditional_t<isConst, const ValueType&, ValueType&>;

private:
  using NodeT = ListElement<Tag>;

  explicit ListIterator(const NodeT* node)
      : node_(const_cast<NodeT*>(node)) {}

public:
  ListIterator() = default;

  ListIterator(const ListIterator& other) noexcept = default;

  ListIterator& operator=(const ListIterator& other) noexcept = default;

  operator ListIterator<ValueType, Tag, true>() const noexcept {
    return ListIterator<ValueType, Tag, true>(node_);
  }

  reference operator*() const noexcept {
    return *(static_cast<pointer>(node_));
  }

  pointer operator->() const noexcept {
    return static_cast<pointer>(node_);
  }

  ListIterator& operator++() noexcept {
    node_ = static_cast<NodeT*>(node_->next_);
    return *this;
  }

  ListIterator operator++(int) noexcept {
    ListIterator tmp = *this;
    ++(*this);
    return tmp;
  }

  ListIterator& operator--() noexcept {
    node_ = static_cast<NodeT*>(node_->prev_);
    return *this;
  }

  ListIterator operator--(int) noexcept {
    ListIterator tmp = *this;
    --(*this);
    return tmp;
  }

  bool operator==(const ListIterator<ValueType, Tag, true>& other) const noexcept {
    return node_ == other.node_;
  }

  bool operator!=(const ListIterator<ValueType, Tag, true>& other) const noexcept {
    return !(*this == other);
  }

private:
  NodeT* node_;

  template <typename T_, typename Tag_>
  friend class List;

  template <typename ValueType_, typename Tag_, bool isConst_>
  friend class ListIterator;
};

template <typename T, typename Tag = DefaultTag>
class List {
  static_assert(std::is_base_of_v<ListElement<Tag>, T>, "T must derive from ListElement");
  using NodeT = ListElement<Tag>;

public:
  using Iterator = ListIterator<T, Tag, false>;
  using ConstIterator = ListIterator<T, Tag, true>;

  // O(1)
  List() noexcept = default;

  // O(1)
  ~List() noexcept = default;

  List(const List&) = delete;

  List& operator=(const List&) = delete;

  // O(1)
  List(List&& other) noexcept
      : List() {
    operator=(std::move(other));
  }

  // O(1)
  List& operator=(List&& other) noexcept {
    if (!other.sentinel_.only_one()) {
      sentinel_ = std::move(other.sentinel_);
    } else {
      sentinel_.unlink();
    }
    return *this;
  }

  // O(1)
  bool empty() const noexcept {
    return sentinel_.only_one();
  }

  // O(n)
  std::size_t size() const noexcept {
    std::size_t size = 0;
    auto current = sentinel_.next_;
    while (current != &sentinel_) {
      ++size;
      current = current->next_;
    }
    return size;
  }

  // O(1)
  T& front() noexcept {
    return *(static_cast<T*>(static_cast<NodeT*>(sentinel_.next_)));
  }

  // O(1)
  const T& front() const noexcept {
    return *(static_cast<T*>(static_cast<NodeT*>(sentinel_.next_)));
  }

  // O(1)
  T& back() noexcept {
    return *(static_cast<T*>(static_cast<NodeT*>(sentinel_.prev_)));
  }

  // O(1)
  const T& back() const noexcept {
    return *(static_cast<T*>(static_cast<NodeT*>(sentinel_.prev_)));
  }

  // O(1)
  void push_front(T& value) noexcept {
    insert(begin(), value);
  }

  // O(1)
  void push_back(T& value) noexcept {
    insert(end(), value);
  }

  // O(1)
  void pop_front() noexcept {
    erase(begin());
  }

  // O(1)
  void pop_back() noexcept {
    erase(--end());
  }

  // O(1)
  void clear() noexcept {
    sentinel_.unlink();
  }

  // O(1)
  Iterator begin() noexcept {
    return Iterator(static_cast<NodeT*>(sentinel_.next_));
  }

  // O(1)
  ConstIterator begin() const noexcept {
    return ConstIterator(static_cast<const NodeT*>(sentinel_.next_));
  }

  // O(1)
  Iterator end() noexcept {
    return Iterator(static_cast<NodeT*>(&sentinel_));
  }

  // O(1)
  ConstIterator end() const noexcept {
    return ConstIterator(static_cast<const NodeT*>(&sentinel_));
  }

  // O(1)
  Iterator insert(ConstIterator pos, T& value) noexcept {
    NodeT* node = &as_node(value);
    if (node == pos.node_) {
      return Iterator(node);
    }

    node->unlink();
    NodeT* pos_node = pos.node_;

    node->prev_ = pos_node->prev_;
    node->next_ = pos_node;

    pos_node->prev_->next_ = node;
    pos_node->prev_ = node;
    return Iterator(node);
  }

  // O(1)
  Iterator erase(ConstIterator pos) noexcept {
    return erase(pos, std::next(pos));
  }

  // additional, O(1);
  Iterator erase(ConstIterator first, ConstIterator last) noexcept {
    auto first_prev = first.node_->prev_;

    first.node_->prev_ = last.node_->prev_;
    last.node_->prev_->next_ = first.node_;

    first_prev->next_ = last.node_;
    last.node_->prev_ = first_prev;

    return Iterator(last.node_);
  }

  // O(1)
  void splice(ConstIterator pos, List& other, ConstIterator first, ConstIterator last) noexcept {
    if (first == last) {
      return;
    }
    ConstIterator end = last;
    --end;
    other.erase(first, last);
    end.node_->next_ = pos.node_;
    first.node_->prev_ = pos.node_->prev_;
    pos.node_->prev_->next_ = first.node_;
    pos.node_->prev_ = end.node_;
  }

  template <typename T_, typename Tag_>
  friend class List;

private:
  static NodeT& as_node(T& element) {
    return static_cast<NodeT&>(element);
  }

  NodeT sentinel_;
};

} // namespace ct::intrusive
