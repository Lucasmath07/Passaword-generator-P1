#include <array>
#include <cmath>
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

bool TipoExtenso(const std::string &argumento, std::string padrao)
{
  
  /*Alteração senha validação*/
  if(padrao == "--len")
  {
    const size_t tamanho_argumento{argumento.length()};
    size_t indice = argumento.find_last_of(padrao);

    if(indice < tamanho_argumento && indice >= 0)
    {
      if(std::isdigit(argumento[indice + 1]))
      {
        int numero = argumento[indice + 1] % 48; /*resta de divisão por 48, pois o 48 é o zero na tabela ascii*/
        std::cout << numero << "\n";
        if(numero != 0)
        {
          return true;
        }
        else 
        {
          usage("Problema no comando de modificar senha");
        }
      }
    }
  }
  else 
  {
    const size_t tamanho_argumento{argumento.length()};
    size_t indice = argumento.find_last_of(padrao);

    if(indice < tamanho_argumento && indice >= 0)
    {
      return true;
    }
  }

  return true;
}



bool alterou(const std::string &argumento)
{
  std::array<std::string, 11> arra
  {"--len", "--lower", "--upper", "--digits", "--logogramas","--punctuation", "--quotes", "--slashes", "--math", "--braces", "--all-group"} ;
  
  for(const std::string &palavra : arra)
  {
    bool a = TipoExtenso(argumento, palavra);
  }

  return true;
}

/// Validates and parses the command line arguments
void validate_arguments(int argc, char* argv[], RunningOptions& run_options) {
  
  std::string argumentos{};
  for(short int i = 1; argc > i; i++)
  {
    argumentos+=argv[i];
  }

  std::transform(argumentos.begin(), argumentos.end(), argumentos.begin(), ::tolower);

  bool teste = redifiniu_tamanho(argumentos);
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
