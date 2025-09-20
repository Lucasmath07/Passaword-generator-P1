#ifndef FUNCOES_HPP
#define FUNCOES_HPP

#include <cstddef>
#include <string>
#include <vector>
#include <random>

//== Some default values.
constexpr size_t default_pass_length{ 7 };

/// This struct stores the options passed in via CLI.
struct RunningOptions {

  size_t pass_length{ default_pass_length };  
  bool show_password_strength{ false };
  bool force{ false };                  
  bool use_lower{ false };
  bool use_upper{ false };
  bool use_digits{ false };
  bool use_logograms{ false };
  bool use_punctuation{ false };
  bool use_quotes{ false };
  bool use_slashes{ false };
  bool use_math{ false };
  bool use_braces{ false };

  //std::array<bool, 8> arr{1,0,0,0,0,0,0,0}; /*Tipos de caracteres*/ ver uma forma (provavelmente usando unordered_map) para associar os resultados ao array
  bool verbose{false};
  bool help{false};
};

void validagrupoativos(const RunningOptions& run_options, std::vector<unsigned short int>& grupovalidos);

void sortear();

void permutar(std::string &password);

void Classificador_entropia(std::string &classificador, const unsigned short int entropia);

bool ValidarArgumentoDeTamanho(const std::string &Argumento);

void seleciona_caracteres(std::vector<std::string>& vetor_organizado, std::vector< unsigned short int >& grupo_validos);

char escolher_caractere(std::string& grupo, std::mt19937& gen);

std::string controlar_caracteres(std::vector<std::string> &vetor_caracteres, RunningOptions& run_options);

#endif 