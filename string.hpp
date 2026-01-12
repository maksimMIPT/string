#include <cstring>
#include <iostream>
#include <vector>

class String {
 public:
  String();
  String(size_t size, char character);
  String(const char* character);
  String(const String& other);
  String& operator=(const String& other);
  ~String();

  void Clear();
  void PushBack(char character);
  void PopBack();

  void Resize(size_t new_size);
  void Resize(size_t new_size, char character);
  void Reserve(size_t new_cap);
  void ShrinkToFit();

  void Swap(String& other);

  const char& operator[](size_t index) const;
  char& operator[](size_t index);
  const char& Front() const;
  char& Front();
  const char& Back() const;
  char& Back();

  bool Empty() const;
  size_t Size() const;
  size_t Capacity() const;
  const char* Data() const;
  char* Data();

  std::strong_ordering operator<=>(const String& other) const;
  bool operator==(const String& other) const;

  String& operator+=(const String& other);
  String& operator*=(size_t count);
  String operator+(const String& other) const;
  String operator*(size_t count) const;

  std::vector<String> Split(const String& delim = " ");
  String Join(const std::vector<String>& strings) const;

 private:
  void Reallocate(size_t new_capacity);
  static size_t GetNewCapacity(size_t need_capacity, size_t new_capacity);
  size_t size_;
  size_t capacity_;
  char* begin_ = nullptr;
};

std::istream& operator>>(std::istream& in, String& cur);
std::ostream& operator<<(std::ostream& out, const String& cur);