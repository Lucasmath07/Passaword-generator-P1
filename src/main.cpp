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
#include <chrono>
#include <random>
#include "funcoes/funcoes.hpp"
#include <numeric>


/// Show help screen and error message

void usage(std::string_view msg = "") {

    if(!msg.empty()){ //se a função for chamada vazia ela retorna a mensagem de help
        std::cout << "Erro: " << msg << "\n\n";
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

              exit(EXIT_FAILURE);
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
                ++i;
                std::string senhatamnhostring = argv[i];
                for(int i = 0; senhatamnhostring.length() > i; i++ )
                {
                    if(!isdigit(senhatamnhostring[i]))
                    {
                        usage("Voce esqueceu de digitar o valor do tamanho da senha");
                        exit(EXIT_FAILURE);
                    }
                }

                int valor = std::stoi(senhatamnhostring); 

                //valor = (valor >= 1) ? run_options.pass_length = valor : usage("Valor menor ou igual a 0"); 
                if(valor >= 1){
                    run_options.pass_length = valor;
                    //++i;
                }
                else
                {
                    usage("Valor menor ou igual a 0");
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
                    else if(arg[j] == 'l'){
                        run_options.use_lower = true;
                    }
                    else{
                        usage("tag desconhecda: -" + arg[j]);
                        exit(EXIT_FAILURE);
                
                    }
                }
            }
            else{
                usage(std::string("Argumento desconhecido: ") + arg); //nao funciona bem AINDA
                //exit(EXIT_FAILURE);
            }
        }
    }
}
  //Todo

void seleciona_caracteres(std::vector<std::string>& vetor_organizado, std::vector< unsigned short int >& grupo_validos){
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
    /*Nessa vector usamos o numero que guardamos do grupo exemplo {2,4} tamanho igual a 2, e vamos passar pelo 2 e 4 que acessamos pelo indice do vector*/
    for(int i =0;i < grupo_validos.size();++i){
        vetor_organizado.push_back(caracteres_dos_grupos[grupo_validos[i]]);
    }
}
char escolher_caractere(std::string& grupo, std::mt19937& gen) {

    std::uniform_int_distribution<> dist(0, grupo.size() - 1); //revisar funcionamento
    int indice = dist(gen);

    char escolhido = grupo[indice]; //escolhe um caracter de um grupo

    std::iter_swap(grupo.begin() + indice, grupo.end()-1); //ver uma forma de colocar o grupo como iterador
    grupo.pop_back(); // metodo para reduzir o tamanho a partir do ultimo elemento
    
    return escolhido;
}

std::string controlar_caracteres(std::vector<std::string> &vetor_caracteres, RunningOptions& run_options){
    std::string grupo{};
    std::string senha{};

    const std::vector<std::string> vetor_reset_caracteres = vetor_caracteres; 

    std::mt19937 gen(std::chrono::high_resolution_clock::now().time_since_epoch().count()); //gerador de semente, revisar 
    size_t i = 0; 
    size_t grupos_esgotados = 0;

    while (senha.size() < run_options.pass_length) {
        if (vetor_caracteres[i].empty()) {
            i = (i >= vetor_caracteres.size() - 1)  ?  0 : i + 1;

            if (grupos_esgotados == vetor_reset_caracteres.size()) {
                std::cout << ">>> Aviso: Todos os caracteres únicos foram usados. Reutilizando...\n"; //para teste
                vetor_caracteres = vetor_reset_caracteres; // faz o resert
                grupos_esgotados = 0; 
            }
            continue; //vai para a proxima iteraçao do while ao inves de continuar a partir daqui
        }


        senha.push_back(escolher_caractere(vetor_caracteres[i], gen));
        
        if (vetor_caracteres[i].empty()) {
            grupos_esgotados++;
        }
        
        i = (i >= vetor_caracteres.size() - 1) ? 0 : i + 1;
        
    }

    return senha;
}

std::string generate_password(RunningOptions& run_options) {
  
    std::string password; /*Palavra que vai compor a minha letra*/
        
    std::vector<unsigned short int> grupovalidos{};
    
    validagrupoativos(run_options, grupovalidos); /*Vou ter o indice de todos os grupos que vão compor a minha senha*/

    if(grupovalidos.size() == 0){ //resolve o problema do lower. para checar se o vector de grupos validos está vazio.
        std::cout << " Aviso: voce nao digitou os grupos de caracteres da sua senha, por padrao sera lower " << "\n";
        run_options.use_lower = true;
        validagrupoativos(run_options, grupovalidos);
    }

    if(grupovalidos.size() > run_options.pass_length && !run_options.force){
        std::cout << "\n AVISO: o tamanho da sua senha não é compativel com a quantidade de tipos de carcteres selecionados. \n\n"; //usar usage
        //em caso de conflito vamos manter o tamanho inicial que o usuario passar e mandar um aviso
    }

    std::vector<std::string> vetor_caracteres{};

    seleciona_caracteres(vetor_caracteres, grupovalidos); //manda os grupos validados para um vector onde só há grupos validos

    password = controlar_caracteres(vetor_caracteres, run_options);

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
