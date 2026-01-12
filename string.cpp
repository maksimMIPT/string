#include "string.hpp"

void String::Reallocate(size_t new_capacity) {
  char* new_begin = new char[new_capacity + 1];
  if (begin_ != nullptr) {
    std::memcpy(new_begin, begin_, size_ + 1);
  }
  delete[] begin_;
  begin_ = new_begin;
}

size_t String::GetNewCapacity(size_t need_capacity, size_t new_capacity) {
  while (need_capacity > new_capacity) {
    if (new_capacity == 0) {
      new_capacity = 1;
    } else {
      new_capacity *= 2;
    }
  }
  return new_capacity;
}

String::String() : size_(0), capacity_(0) {
  Reallocate(capacity_);
  begin_[size_] = '\0';
}

String::String(size_t size, char character) : size_(size), capacity_(size) {
  Reallocate(capacity_);
  std::memset(begin_, character, size_);
  begin_[size_] = '\0';
}

String::String(const char* character)
    : size_(std::strlen(character)), capacity_(size_) {
  Reallocate(capacity_);
  std::memcpy(begin_, character, size_ + 1);
}

String::String(const String& other) : size_(other.size_), capacity_(size_) {
  Reallocate(capacity_);
  std::memcpy(begin_, other.begin_, size_ + 1);
}

String& String::operator=(const String& other) {
  if (this == &other) {
    return *this;
  }
  if (capacity_ < other.size_) {
    String ans(other);
    Swap(ans);
  } else {
    std::memcpy(begin_, other.begin_, other.size_);
    size_ = other.size_;
    begin_[size_] = '\0';
  }
  return *this;
}

String::~String() { delete[] begin_; }

void String::Clear() {
  size_ = 0;
  begin_[0] = '\0';
}

void String::PushBack(char character) {
  if (size_ + 1 > capacity_) {
    capacity_ = GetNewCapacity(size_ + 1, capacity_);
    Reallocate(capacity_);
  }
  begin_[size_] = character;
  ++size_;
  begin_[size_] = '\0';
}

void String::PopBack() {
  --size_;
  begin_[size_] = '\0';
}

void String::Resize(size_t new_size) { Resize(new_size, '\0'); }

void String::Resize(size_t new_size, char character) {
  if (new_size < size_) {
    size_ = new_size;
    begin_[size_] = '\0';
    return;
  }
  if (new_size > capacity_) {
    capacity_ = new_size;
    Reallocate(capacity_);
  }
  std::memset(begin_ + size_, character, new_size - size_);
  size_ = new_size;
  begin_[size_] = '\0';
}

void String::Reserve(size_t new_capacity) {
  if (new_capacity > capacity_) {
    capacity_ = new_capacity;
    Reallocate(capacity_);
  }
}

void String::ShrinkToFit() {
  if (capacity_ > size_) {
    capacity_ = size_;
    Reallocate(capacity_);
  }
}

void String::Swap(String& other) {
  std::swap(size_, other.size_);
  std::swap(capacity_, other.capacity_);
  std::swap(begin_, other.begin_);
}

const char& String::operator[](size_t index) const { return begin_[index]; }

char& String::operator[](size_t index) { return begin_[index]; }

const char& String::Front() const { return begin_[0]; }

char& String::Front() { return begin_[0]; }

const char& String::Back() const { return begin_[size_ - 1]; }

char& String::Back() { return begin_[size_ - 1]; }

bool String::Empty() const { return size_ == 0; }

size_t String::Size() const { return size_; }

size_t String::Capacity() const { return capacity_; }

char* String::Data() { return begin_; }

const char* String::Data() const { return begin_; }

std::strong_ordering String::operator<=>(const String& other) const {
  for (size_t i = 0; i < std::min(size_, other.size_); ++i) {
    std::strong_ordering order = begin_[i] <=> other[i];
    if (order != std::strong_ordering::equal) {
      return order;
    }
  }
  return size_ <=> other.Size();
}

bool String::operator==(const String& other) const {
  if (size_ != other.size_) {
    return false;
  }
  return (*this <=> other) == std::strong_ordering::equal;
}

String& String::operator+=(const String& other) {
  Reserve(size_ + other.size_);
  std::memcpy(begin_ + size_, other.begin_, other.size_);
  size_ += other.size_;
  begin_[size_] = '\0';
  return *this;
}

String& String::operator*=(size_t count) {
  Reserve(capacity_ * count);
  for (size_t i = 1; i < count; ++i) {
    std::memcpy(begin_ + (size_ * i), begin_, size_);
  }
  size_ *= count;
  return *this;
}

String String::operator+(const String& other) const {
  String ans;
  ans.Reserve(size_ + other.size_);
  ans += *this;
  ans += other;
  return ans;
}

String String::operator*(size_t count) const {
  String ans;
  ans.Reserve(size_ * count);
  for (size_t i = 0; i < count; ++i) {
    ans += *this;
  }
  return ans;
}

std::istream& operator>>(std::istream& in, String& cur) {
  std::istream::sentry sent(in);
  if (!sent) {
    return in;
  }
  cur.Clear();
  char character;
  while (in.get(character)) {
    if (std::isspace(static_cast<unsigned char>(character)) != 0) {
      in.unget();
      break;
    }
    cur.PushBack(character);
  }
  return in;
}

std::ostream& operator<<(std::ostream& out, const String& cur) {
  out << cur.Data();
  return out;
}

std::vector<String> String::Split(const String& delim) {
  size_t num = Size();
  size_t num2 = delim.Size();
  if (num2 == 0) {
    return {*this};
  }
  std::vector<String> ans;
  String cur;
  for (size_t i = 0; i < num; ++i) {
    if (i + num2 - 1 < num) {
      size_t index;
      for (index = i; index < i + num2; ++index) {
        if (begin_[index] != delim[index - i]) {
          cur.PushBack(begin_[i]);
          break;
        }
      }
      if (index == i + num2) {
        ans.push_back(cur);
        cur.Clear();
        i += num2 - 1;
      }
    } else {
      cur.PushBack(begin_[i]);
    }
  }
  ans.push_back(cur);
  return ans;
}

String String::Join(const std::vector<String>& strings) const {
  String ans;
  if (strings.empty()) {
    return ans;
  }
  size_t num = size_ * (strings.size() - 1);
  for (size_t i = 0; i < strings.size(); ++i) {
    num += strings[i].size_;
  }
  ans.Reserve(num);
  ans += strings[0];
  for (size_t i = 1; i < strings.size(); ++i) {
    ans += *this;
    ans += strings[i];
  }
  return ans;
}