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

  std::string encrypt(std::string_view plainTxt, std::string_view secretKey) {
    // ensure secret key contains only letters
    checkKey(secretKey);

    // stores rncrypted txt
    std::string cipherTxt;
    // current letter index in secretKey
    size_t keyIndex{0};
    
    // iterate through each character in plaintext
    for (size_t i{0}; i < plainTxt.length(); i++) {
      // check if current letter is lower
      bool lower{std::islower(plainTxt.at(i)) ? true : false};

      // convert current character into uppercase; for 
      // uppercase and non-letters the characters remains the same
      const char currentChar{gsl::narrow_cast<const char>(
        std::toupper(plainTxt.at(i))
      )};
      
      // if current character is letter; encrypt it
      if (currentChar >= 'A' && currentChar <= 'Z') {
        const int row{std::toupper(secretKey.at(keyIndex)) - 'A'};
        keyIndex = (keyIndex + 1) % secretKey.size();

        const int col{currentChar - 'A'};
        const char cipherChar = m_square.at(row).at(col);

        cipherTxt += (
          lower ? std::tolower(cipherChar) : cipherChar
        );

      }
      else {
        // add non-letter currentChar into cipherTxt
        cipherTxt += currentChar;
      }

    }

    return cipherTxt;
  }

  std::string decrypt(std::string_view cipherTxt, std::string_view secretKey) {
    checkKey(secretKey);

    std::string plainTxt{};
    size_t keyIndex{0};

    for (size_t i{0}; i < cipherTxt.size(); i++) {
      bool lower{std::islower(cipherTxt.at(i)) ? true : false};
      
      const char currentChar{
        gsl::narrow_cast<const char>(std::toupper(cipherTxt.at(i)))
      };
      
      if (currentChar >= 'A' && currentChar <= 'Z') {
        const int row{std::toupper(secretKey.at(keyIndex)) - 'A'};
        keyIndex = (keyIndex + 1) % secretKey.size();

        int col{-1};

        for (int j{0}; j < m_square.at(row).size(); j++) {
          if (m_square.at(row).at(i) == currentChar) {
            col = i;
            break;
          }
        }
        
        const char originalChar{
          gsl::narrow_cast<const char>('A' + col)
        };

        plainTxt += (
          lower ? std::tolower(originalChar) : originalChar
        );

      }
      else {
        plainTxt += currentChar;
      }
    }
    return plainTxt;
  }

private:
  // size of rows and columns of vigenere square
  static constexpr size_t m_size{26};

  // 26 by 26 array to store vigenere square
  std::array<std::array<char, m_size>, m_size> m_square;

  // utility function that check if secret key contains only letters
  static void checkKey(std::string_view key) {
    for (size_t i{0}; i < key.length(); i++) {
      if (std::toupper(key.at(i)) < 'A' || std::toupper(key.at(i)) > 'Z') {
        throw std::invalid_argument("key must be letters");
      }
    }
  }
};

/*
   A  B  C  D  E  F  G  H  I  J  K  L  M  N  O  P  Q  R  S  T  U  V  W  X  Y  Z
A  A  B  C  D  E  F  G  H  I  J  K  L  M  N  O  P  Q  R  S  T  U  V  W  X  Y  Z
B  B  C  D  E  F  G  H  I  J  K  L  M  N  O  P  Q  R  S  T  U  V  W  X  Y  Z  A
C  C  D  E  F  G  H  I  J  K  L  M  N  O  P  Q  R  S  T  U  V  W  X  Y  Z  A  B
D  D  E  F  G  H  I  J  K  L  M  N  O  P  Q  R  S  T  U  V  W  X  Y  Z  A  B  C
E  E  F  G  H  I  J  K  L  M  N  O  P  Q  R  S  T  U  V  W  X  Y  Z  A  B  C  D
F  F  G  H  I  J  K  L  M  N  O  P  Q  R  S  T  U  V  W  X  Y  Z  A  B  C  D  E
G  G  H  I  J  K  L  M  N  O  P  Q  R  S  T  U  V  W  X  Y  Z  A  B  C  D  E  F
H  H  I  J  K  L  M  N  O  P  Q  R  S  T  U  V  W  X  Y  Z  A  B  C  D  E  F  G
I  I  J  K  L  M  N  O  P  Q  R  S  T  U  V  W  X  Y  Z  A  B  C  D  E  F  G  H
J  J  K  L  M  N  O  P  Q  R  S  T  U  V  W  X  Y  Z  A  B  C  D  E  F  G  H  I
K  K  L  M  N  O  P  Q  R  S  T  U  V  W  X  Y  Z  A  B  C  D  E  F  G  H  I  J
L  L  M  N  O  P  Q  R  S  T  U  V  W  X  Y  Z  A  B  C  D  E  F  G  H  I  J  K
M  M  N  O  P  Q  R  S  T  U  V  W  X  Y  Z  A  B  C  D  E  F  G  H  I  J  K  L
N  N  O  P  Q  R  S  T  U  V  W  X  Y  Z  A  B  C  D  E  F  G  H  I  J  K  L  M
O  O  P  Q  R  S  T  U  V  W  X  Y  Z  A  B  C  D  E  F  G  H  I  J  K  L  M  N
P  P  Q  R  S  T  U  V  W  X  Y  Z  A  B  C  D  E  F  G  H  I  J  K  L  M  N  O
Q  Q  R  S  T  U  V  W  X  Y  Z  A  B  C  D  E  F  G  H  I  J  K  L  M  N  O  P
R  R  S  T  U  V  W  X  Y  Z  A  B  C  D  E  F  G  H  I  J  K  L  M  N  O  P  Q
S  S  T  U  V  W  X  Y  Z  A  B  C  D  E  F  G  H  I  J  K  L  M  N  O  P  Q  R
T  T  U  V  W  X  Y  Z  A  B  C  D  E  F  G  H  I  J  K  L  M  N  O  P  Q  R  S
U  U  V  W  X  Y  Z  A  B  C  D  E  F  G  H  I  J  K  L  M  N  O  P  Q  R  S  T
V  V  W  X  Y  Z  A  B  C  D  E  F  G  H  I  J  K  L  M  N  O  P  Q  R  S  T  U
W  W  X  Y  Z  A  B  C  D  E  F  G  H  I  J  K  L  M  N  O  P  Q  R  S  T  U  V
X  X  Y  Z  A  B  C  D  E  F  G  H  I  J  K  L  M  N  O  P  Q  R  S  T  U  V  W
Y  Y  Z  A  B  C  D  E  F  G  H  I  J  K  L  M  N  O  P  Q  R  S  T  U  V  W  X
Z  Z  A  B  C  D  E  F  G  H  I  J  K  L  M  N  O  P  Q  R  S  T  U  V  W  X  Y

XMWUJBVYHXZ
Welcome to encryption


Welcome to encryption
XMWUJBV YH XZXMWUJBVY
Tqh

m_square[X][W]
*/