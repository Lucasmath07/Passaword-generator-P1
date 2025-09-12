#include <cmath>
#include <cstdlib>
#include <iostream>
#include <string>
#include <string_view>
#include <array>
#include <vector>
#include <set>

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

void validagrupoativos(const RunningOptions& run_options, std::vector<int>& grupovalidos)
{
  for(unsigned short int i = 0; run_options.arr.size() > i; i++ )
  {
    if(run_options.arr[i])
    {
      grupovalidos.push_back(i);
    }
  }
}

/// Show help screen and error message
void usage(std::string_view msg = "") {}

/// Validates and parses the command line arguments
void validate_arguments(int argc, char* argv[], RunningOptions& run_options) {
  std::cout << argv[0] << "\n";
  //
}

void sortear()
{

}

void permutar(std::string &password)
{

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

  permutar(password); /*trocas os caracteres*/


  return password;
}

void Classificador_entropia(std::string &classificador, const unsigned short int entropia){
    if(entropia <= 25)
  { 
    classificador = "Very weak";
  }
  else if(entropia <= 45 )
  {
    classificador = "Weak"; 
  }
  else if(entropia <= 80)
  {
    classificador = "Good";
  }
  else if(entropia <= 100)
  {
    classificador = "Strong";
  }
  else {
    classificador = "Very strong";
  }

}
std::string password_quality(std::string_view password) {
  
  unsigned short int entropiax{};
 
  double L = password.size();

  std::set<char> caracteres_distintos(password.begin(), password.end());

  double quantidade = caracteres_distintos.size();

  entropiax = password.size() * (std::log2(quantidade));
  std::string entropia{};
  
  Classificador_entropia(entropia, entropiax);
  //entropia = entropia;
  return entropia;
}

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
