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

void valida_alterou_senha(const std::string argumento)
{
  const std::string grupo = "--len";
  
  if(argumento.find(grupo) != std::string::npos)
  {
    size_t qtd_indice_pos_len{argumento.length() - grupo.length()};
    std::string stringnumeros{""};
    
    size_t i = 0;
    size_t pos = argumento.find_last_of(grupo) + 1;
    while (qtd_indice_pos_len > i && argumento[pos] != '-') {
      pos+=i; 
      if(std::isdigit(argumento[pos]))
      {
        stringnumeros+=argumento[pos];
      }
      else 
      {
        std::cout << "Algo de errado dps do --len" << "\n";
      }
      ++i;
    }
    std::cout << stringnumeros << "\n";
  }
  
}

void valida_grupos_exterso(std::string argumentos, std::string grupo)
{
  if(grupo == "--len")
  {
    valida_alterou_senha(argumentos);
  }
  // else 
  // {
  //   std::cout << "demais" << "\n";
  // }
}

/// Validates and parses the command line arguments
void validate_arguments(int argc, char* argv[], RunningOptions& run_options) {
  
  std::string argumentos{};
  for(short int i = 1; argc > i; i++)
  {
    argumentos+=argv[i];
  }

  std::transform(argumentos.begin(), argumentos.end(), argumentos.begin(), ::tolower);

  const std::array<std::string, 11> GRUPOS
  {   "--len", "--lower", "--upper", "--digits", "--logogramas",
  "--punctuation", "--quotes", "--slashes", "--math", "--braces", "--all-group"} ;

  for(const std::string &grupo : GRUPOS)
  {
    valida_grupos_exterso(argumentos, grupo);
  }

}


std::string generate_password(const RunningOptions& run_options) {
  
  std::string password; /*Palavra que vai compor a minha letra*/
  
  std::vector<int> grupovalidos{};
  validagrupoativos(run_options, grupovalidos); /*Vou ter o indice de todos os grupos que vão compor a minha senha*/
  
  unsigned int contadordecaracteres = 0; 
  while(contadordecaracteres != run_options.pass_length)
  {
    for(const unsigned short int indicegrupo : grupovalidos) /*Passa por cada grupo valido*/
    {
      unsigned short int indice = indicegrupo;

      ++contadordecaracteres;

      if(contadordecaracteres == run_options.pass_length)
      {
        break;  /*Para acaba com a execução quando a senha estive formada*/
      }
    }
  }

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
