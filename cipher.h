#pragma once
#include <algorithm>
#include <array>
#include <iostream>
#include <string>
#include <string_view>
#include <cctype>
#include <stdexcept>
#include <gsl/gsl>

class Cipher {
public:
  Cipher() {
    // array to store the 26 chars A-Z
    std::array<char, m_size> alphabet{};

    // fill alphabet with A-Z
    for (size_t i{0}; i < m_size; i++) {
      alphabet.at(i) = gsl::narrow_cast<char>('A' + i);
    }

    // initialize first row of vigenere square
    m_square.at(0) = alphabet;

    // fill the remaining rows of vigenere square
    for (size_t row{1}; row < m_size; row++) {
      std::ranges::rotate(alphabet, alphabet.begin() + 1);
      m_square.at(row) = alphabet;
    }
  }
private:
  // size of rows and columns of vigenere square
  static constexpr size_t m_size{26};

  // 26 by 26 array to store vigenere square
  std::array<std::array<char, m_size>, m_size> m_square;
};