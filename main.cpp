#include <iostream>
#include <string>
#include <print>
#include "cipher.h"

int main() {
  Cipher cipher{};
  
  std::string txt{};
  std::string key{};

  std::print("Enter the text to encrypt:\n\t");
  std::getline(std::cin, txt);
  
  std::print("\nEnter the secret key:\n\t");
  std::getline(std::cin, key);

  std::print("Encrypt:\n\t{}\n\n", cipher.encrypt(txt, key));

  std::print("Decrypt:\n\t{}\n\n", cipher.decrypt(txt, key));

}

