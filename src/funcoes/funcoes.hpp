#ifndef FUNCOES_HPP
#define FUNCOES_HPP

#include <iostream>
#include <string>
#include <array>
#include <vector>

//== Some default values.
constexpr size_t default_pass_length{ 7 };

/// This struct stores the options passed in via CLI.
struct RunningOptions {

  size_t pass_length{ default_pass_length };  //!< Password length.
  bool show_password_strength{ false };
  std::array<bool, 8> arr{1,0,0,0,0,0,0,0}; /*Tipos de caracteres*/
  bool verbose{false};
  bool help{false};
};

void validagrupoativos(const RunningOptions& run_options, std::vector<int>& grupovalidos);

void sortear();

void permutar(std::string &password);

void Classificador_entropia(std::string &classificador, const unsigned short int entropia);

#endif 