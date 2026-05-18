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

/////////
// decrypt has a problem
/////////

  // std::string decrypt(std::string_view cipherTxt, std::string_view secretKey) {
  //   checkKey(secretKey);

  //   std::string plainTxt{};
  //   size_t keyIndex{0};

  //   for (size_t i{0}; i < cipherTxt.size(); i++) {
  //     bool lower{std::islower(cipherTxt.at(i)) ? true : false};
      
  //     const char currentChar{
  //       gsl::narrow_cast<const char>(std::toupper(cipherTxt.at(i)))
  //     };
      
  //     if (currentChar >= 'A' && currentChar <= 'Z') {
        
  //       const int row{std::toupper(secretKey.at(keyIndex)) - 'A'};
  //       keyIndex = (keyIndex + 1) % secretKey.size();

  //       int col{-1};

  //       for (int j{0}; j < m_square.at(row).size(); j++) {
  //         if (m_square.at(row).at(j) == currentChar) {
  //           col = j;
  //           break;
  //         }
  //       }
        
  //       const char originalChar{
  //         gsl::narrow_cast<const char>('A' + col)
  //       };

  //       plainTxt += (
  //         lower ? std::tolower(originalChar) : originalChar
  //       );

  //     }
  //     else {
  //       plainTxt += currentChar;
  //     }
  //   }
  //   return plainTxt;
  // }

  std::string decrypt(
      std::string_view ciphertext, std::string_view secret) {

      checkKey(secret); // ensure secret key contains only letters

      std::string plaintext{}; // stores unencrypted text
      size_t keyIndex{0}; // current letter index in secret key

      for (size_t i{0}; i < ciphertext.size(); ++i) {
         // determine whether character at i is lowercase so we can 
         // place a corresponding lowercase letter in plainText
         const bool lower{std::islower(ciphertext.at(i)) ? true : false};

         // convert currentChar to uppercase; for uppercase 
         // letters and non-letters the character remains the same
         const char currentChar{gsl::narrow_cast<const char>(
            std::toupper(ciphertext.at(i)))};

         // if current is a letter decrypt it
         if ('A' <= currentChar && currentChar <= 'Z') {
            // to get the row index in the Vigen�re square, select the 
            // character at keyIndex in the secret key, convert it to 
            // uppercase and subtract 'A' from it
            const int row{std::toupper(secret.at(keyIndex)) - 'A'};

            // increment the keyIndex, ensuring that it is  
            // reset to 0 if keyIndex reaches secret.size()
            keyIndex = (keyIndex + 1) % secret.size();

            // column in the Vigen�re square
            int column{-1};

            // find currentChar's column in Vigen�re square's current row
            for (int i{0}; i < m_square.at(row).size(); ++i) {
               if (m_square.at(row).at(i) == currentChar) {
                  column = i;
                  break;
               }
            }

            // determine original character  
            const char originalChar{
               gsl::narrow_cast<const char>('A' + column)};

            // add originalChar to plaintext in the correct case
            plaintext +=
               (lower ? std::tolower(originalChar) : originalChar);
         }
         else {
            plaintext += currentChar; // add non-letter to plaintext
         }
      }

      return plaintext; // return the unencrypted text
   }
//////////////////////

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

