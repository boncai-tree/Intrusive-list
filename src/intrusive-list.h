#pragma once

#include <cstddef>
#include <type_traits>

namespace ct::intrusive {

class DefaultTag;

template <typename Tag = DefaultTag>
class ListElement {};

template <typename T, typename Tag = DefaultTag>
class List {
  static_assert(std::is_base_of_v<ListElement<Tag>, T>, "T must derive from list_element");

public:
  using Iterator = void;
  using ConstIterator = void;

public:
  // O(1)
  List() noexcept;

  // O(1)
  ~List();

  List(const List&) = delete;
  List& operator=(const List&) = delete;

  // O(1)
  List(List&& other) noexcept;

  // O(1)
  List& operator=(List&& other) noexcept;

  // O(1)
  bool empty() const noexcept;

  // O(n)
  size_t size() const noexcept;

  // O(1)
  T& front() noexcept;

  // O(1)
  const T& front() const noexcept;

  // O(1)
  T& back() noexcept;

  // O(1)
  const T& back() const noexcept;

  // O(1)
  void push_front(T& value) noexcept;

  // O(1)
  void push_back(T& value) noexcept;

  // O(1)
  void pop_front() noexcept;

  // O(1)
  void pop_back() noexcept;

  // O(1)
  void clear() noexcept;

  // O(1)
  Iterator begin() noexcept;

  // O(1)
  ConstIterator begin() const noexcept;

  // O(1)
  Iterator end() noexcept;

  // O(1)
  ConstIterator end() const noexcept;

  // O(1)
  Iterator insert(ConstIterator pos, T& value) noexcept;

  // O(1)
  Iterator erase(ConstIterator pos) noexcept;

  // O(1)
  void splice(ConstIterator pos, List& other, ConstIterator first, ConstIterator last) noexcept;
};

} // namespace ct::intrusive
