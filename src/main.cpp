#include <array>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>
#include <set>
#include <algorithm>
#include "funcoes/funcoes.hpp"

/// Show help screen and error message

void usage(std::string_view msg = "") {}


/// Validates and parses the command line arguments
void validate_arguments(int argc, char* argv[], RunningOptions& run_options) {
  
  //Todo
}

std::string generate_password(const RunningOptions& run_options) {
  
  std::string password; /*Palavra que vai compor a minha letra*/
  
  std::vector<int> grupovalidos{};
  validagrupoativos(run_options, grupovalidos); /*Vou ter o indice de todos os grupos que vão compor a minha senha*/

  permutar(password); 

  return password;
}

std::string password_quality(std::string_view password) {
  
  std::set<char> caracteres_distintos(password.begin(), password.end()); /*Função que retorna somente os caractes distinto do intervalo*/

  double quantidade = caracteres_distintos.size(); 

  unsigned short int valor_entropia = password.size() * (std::log2(quantidade));

  std::string classificacao{};
  Classificador_entropia(classificacao, valor_entropia);
  return classificacao;
}

/*Para executar main.cpp funcoes/funcoes.cpp*/

int main(int argc, char* argv[]) {
  RunningOptions run_options;  // Stores incoming arguments.

  // (1) Validate command line arguments.
  std::cout << "Welcome to passgen v 1.0, © DIMAp 2025\n\n";
  validate_arguments(argc, argv, run_options);
  // (2) Generate password.
  auto password = generate_password(run_options);
  std::cout << ">>> The generated password is:\n" << password << "\n\n";
  // (3) Show password quality if requested.
  if (run_options.show_password_strength) {
    std::cout << ">>> Password strength: " << password_quality(password) << "\n\n";
  }

  return EXIT_SUCCESS;
}
