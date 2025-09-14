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

size_t Valida_alterou_senha(const std::string &argumento)
{
  const std::string grupo{"--len"};

  size_t Indice = argumento.find(grupo);

  if(Indice != std::string::npos)
  {
    size_t Indice_Fim = argumento.find_first_of(grupo);
    std::string String_Numeros{};
    for(size_t i = Indice_Fim + 1; argumento[i] != '-' ; i++)
    {
      if(isdigit(argumento[i]))
      {
        String_Numeros+=argumento[i];
      }
      else 
      {
        usage("Caractere indefido para definir tamanho da senha");
      }
    }

    /*Depois virar isso em função no outro arquivo, pois ficou exterso o codigo*/
    size_t Tamanho_Senha{0};
    size_t String_Numero_tamanho = String_Numeros.length();
    size_t indicebase10 = String_Numero_tamanho - 1; /*Esse indice vai ser usando para fazer a potenciação da base 10 para compor o numero da caracteres da senha*/
    for(size_t i = 0; String_Numero_tamanho > i; i++)
    {
      size_t numero = String_Numeros[i] % 48; /*Para tranformar em numero, o 48 é o 0 na tabela ascii*/
      if(indicebase10 == 0)
      {
        Tamanho_Senha+=numero;
        break;
      }
      size_t potencia = pow(10, indicebase10);
      if(numero == 0)
      {
        Tamanho_Senha+=potencia;
      }
      else 
      {
        Tamanho_Senha+= (potencia * numero);
      }
      --indicebase10;
    }
  }
  else {
    usage("Mensagem de tamanho digitada errada");
    return EXIT_SUCCESS;
  }

  return EXIT_SUCCESS;
}

bool TipoExtenso(std::string &argumento, std::string grupo)
{
  
  /*Alteração senha validação*/
  if(argumento.find("--len") != std::string::npos)
  {
    Valida_alterou_senha(argumento);
  }
  else 
  {
    if(argumento.find(grupo) != std::string::npos)
    {
      argumento.erase(argumento.find(grupo), argumento.find_last_of(grupo));
      
    }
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

  const std::array<std::string, 11> GRUPOS_EXTERSO
  {"--len", "--lower", "--upper", "--digits", "--logogramas",
  "--punctuation", "--quotes", "--slashes", "--math", "--braces", "--all-group"} ;

  for(const std::string &grupos : GRUPOS_EXTERSO)
  {
    bool a = TipoExtenso( argumentos, grupos );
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
