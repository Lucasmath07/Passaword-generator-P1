#include <array>
#include <cctype>
#include <cmath>
#include <cstddef> 
#include <cstdlib> //para o exit(failure) e exit(success)
#include <iostream>
#include <string>
#include <string_view>
#include <vector>
#include <set>
#include <algorithm>
#include "funcoes/funcoes.hpp"


/// Show help screen and error message

void usage(std::string_view msg = "") {

    if(!msg.empty()){ //se a função for chamada vazia ela retorna a mensagem de help
        std::cerr << "Erro: " << msg << "\n\n";
    }
    std::cout << "This program generates passwords of specific length\n"
              << "based on the selection of groups of characters.\n\n"
              << "Usage: passgen [<options>]\n"
              << "  --len n            Size of the password (default is 7).\n"
              << "  -f, --force        Force program to preserve the requested password length,\n"
              << "                     even if the number of groups requested is greater than\n"
              << "                     the password length.\n"
              << "  -l, --lower        Add random characters from [a-z].\n"
              << "  -u, --upper        Add random characters from [A-Z].\n"
              << "  -d, --digits       Add random characters from [0-9].\n"
              << "  -o, --logograms    Add random characters from [#$%&@^`~].\n"
              << "  -p, --punctuation  Add random characters from [.,;:].\n"
              << "  -q, --quotes       Add random characters from [\"'].\n"
              << "  -s, --slashes      Add random characters from [\\/|_-].\n"
              << "  -m, --math         Add random characters from [*+!?=].\n"
              << "  -b, --braces       Add random characters from [{}[]()].\n"
              << "  -a, --all-groups   Add random characters from all the above groups.\n"
              << "  -v, --verbose      Prints extra information besides the password.\n"
              << "  -h, --help         Show this help screen.\n";
    
}


/// Validates and parses the command line arguments
void validate_arguments(int argc, char* argv[], RunningOptions& run_options) {
  
    for(int i = 1; i < argc; i++){

        std::string arg = argv[i];

        transform(arg.begin(),arg.end(),arg.begin(),::tolower);

        if(arg == "--help" || arg == "-h"){
            run_options.help = true;
            usage(""); 
            exit(EXIT_SUCCESS); //funciona como um break para o programa inteiro. pesquisar outras formas, pois pode ocorrer vazamento de memoria
        }
        else if(arg == "--len"){
        //std::cout << "Passou" << "\n";

            if(i+1 < argc){  

                int valor = std::stoi(argv[i+1]); 

                if(valor >= 1){
                    run_options.pass_length = valor;
                    ++i;
                    
                }
                else{
                    usage("Voce esqueceu de digitar o valor do tamanho da senha");
                    exit(EXIT_FAILURE);
                    
                }
        
            }
        }
        else if(arg == "-f" || arg == "--force"){
            run_options.force = true;
            /*
            if(i+1 < argc){
                int novo_tamanho = std::stoi(argv[i+1]);
            //TODO: modificar argc na passagem para a outra fun
            }
            else{
                usage("Voce esqueceui do tamanho");
                exit(EXIT_FAILURE);
            }*/
            //TODO: argc = arg+1

        }
        else if (arg == "--upper" || arg == "-u") {
            run_options.use_upper = true;
        }
        else if (arg == "--digits" || arg == "-d") {
            run_options.use_digits = true;
        }
        else if (arg == "--logograms" || arg == "-o") {
            run_options.use_logograms = true;
        }
        else if (arg == "--punctuation" || arg == "-p") {
            run_options.use_punctuation = true;
        }
        else if (arg == "--quotes" || arg == "-q") {
            run_options.use_quotes = true;
        }
        else if (arg == "--slashes" || arg == "-s") {
            run_options.use_slashes = true;
        }
        else if (arg == "--math" || arg == "-m") {
            run_options.use_math = true;
        }
        else if (arg == "--braces" || arg == "-b") {
            run_options.use_braces = true;
        }
        else if (arg == "--verbose" || arg == "-v"){
            run_options.verbose = true;
        }
        else if (arg == "--lower") {
            run_options.use_lower = true;
        }
        else{
            if(arg[0] == '-'){    
                for(int j=1;j<arg.size();j++){

                    if( arg[j] == 'u'){
                        run_options.use_upper = true;
                    }
                    else if(arg[j] == 'p'){
                        run_options.use_punctuation = true;
                    }
                    else if( arg[j] == 'q'){
                        run_options.use_quotes = true;
                    }
                    else if(arg[j] == 'd'){
                        run_options.use_digits = true;
                    }
                    else if(arg[j] == 'o'){
                        run_options.use_logograms = true;
                    }
                    else if(arg[j] =='m'){
                        run_options.use_math = true;
                    }
                    else if( arg[j] == 's'){
                        run_options.use_slashes = true;
                    }
                    else if(arg[j] == 'a'){
                        run_options.use_lower = true;
                        run_options.use_upper = true;
                        run_options.use_digits = true;
                        run_options.use_logograms = true;
                        run_options.use_punctuation = true;
                        run_options.use_quotes = true;
                        run_options.use_slashes = true; 
                        run_options.use_math = true;
                        run_options.use_braces = true;
                    }
                    else if(arg[j] == 'v'){
                        run_options.verbose = true;
                        run_options.show_password_strength = true; //TODO:confirmar se é aqui mesmo
                    }
                    else{
                        usage("tag desconhecda: -" + arg[j]);
                        exit(EXIT_FAILURE);
                
                    }
                }
            }
            else{
                usage(std::string("Argumento desconhecido: ") + arg); //nao funciona bem ainda
                exit(EXIT_FAILURE);
            }
        }
    }
}
  //Todo

void seleciona_caracteres(std::vector<std::string>& vetor_organizado, std::vector<int>& grupo_validos){
    const std::vector<std::string> caracteres_dos_grupos = {
        "abcdefghijklmnopqrstuvwxyz",
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ",
        "0123456789",
        "#$%&@^`~", 
        ".,;:", 
        "\"'",
        "\\/|_-",
        "*+!?=", 
        "{}[]()" 
    };
    for(int i =0;i < grupo_validos.size();++i){
        vetor_organizado.push_back(caracteres_dos_grupos[grupo_validos[i]]);
    }
}
std::string generate_password(const RunningOptions& run_options) {
  
    std::string password; /*Palavra que vai compor a minha letra*/
    
    
    std::vector<int> grupovalidos{};

    validagrupoativos(run_options, grupovalidos); /*Vou ter o indice de todos os grupos que vão compor a minha senha*/

    std::vector<std::string> vetor_caracteres{};

    seleciona_caracteres(vetor_caracteres, grupovalidos);

    permutar(password); 
  
    std::string argumento;
    for(int i = 1; i < grupovalidos.size();++i){
        argumento =  vetor_caracteres[i]; 
        std::cout << argumento << " ";
    
        ///for(int i =0 ;i <argumento.size();++i){
        //std::cout << argumento[i] << " ";
        //}
    }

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
