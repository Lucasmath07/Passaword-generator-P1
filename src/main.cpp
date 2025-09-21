#include <cctype>
#include <cmath>
#include <cstdlib> //para o exit(failure) e exit(success)
#include <iostream>
#include <string>
#include <string_view>
#include <vector>
#include <set>
#include <algorithm>

/*Arquivos de funções*/
#include "funcoes/funcoes.hpp"

/**
 * @brief Usando para mostra mensagens de erro ao usuario
 * 
 * @param msg mensagem que vai ser passada
 */
void usage(std::string_view msg = "") {

    if(!msg.empty()){ //se a função for chamada vazia ela retorna somente a mensagem de help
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

/**
 * @brief Validar argumentos de entrada do usuario
 * 
 * @param argc vector de char,
 * @param argv Quantidade de argumentos passado na execução do programa
 * @param run_options struct que possui os argumentos que podem ser ultilizados pelo user 
 */
void validate_arguments(int argc, char* argv[], RunningOptions& run_options) {
  
    for(int i = 1; i < argc; i++){

        std::string arg = argv[i];

        transform(arg.begin(),arg.end(),arg.begin(),::tolower);

        if(arg == "--help" || arg == "-h"){
            run_options.help = true;
            usage(""); 
        }
        else if(arg == "--len"){

            if(i+1 < argc){  
                ++i;

                if(!ValidarArgumentoDeTamanho(argv[i]))
                {
                    std::string Invalidos{argv[i]};
                    std::string MensagemErro = "O argumento de tamanho da senha esta invalido, por favor verifique os caracteres digitados " + Invalidos;
                    usage(MensagemErro);
                }

                run_options.pass_length = std::stoi(argv[i]);
            }
            else {
                usage("Faltou informar o comprimento da senha");
            }
        }
        else if(arg == "-f" || arg == "--force"){
            run_options.force = true;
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
                std::string ArgumentosInvalidos{};
                bool Ehvalido{true};    
                for(int j=1 ;j < arg.size() ; j++){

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
                    else if (arg[j] == 'b') {
                        run_options.use_braces = true;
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
                        if(!Ehvalido)
                        {
                            ArgumentosInvalidos+=" e ";
                        }
                        ArgumentosInvalidos = ArgumentosInvalidos + "'" + arg[j] + "'";
                        Ehvalido = false;
                    }
                }
                if(!Ehvalido)
                {
                    usage("tag desconhecda: " + arg + ". Sendo mais especifico são os caracteres " + ArgumentosInvalidos + '.');
                }
            }
            /*Vai entrar nessa condição quando o argumento verificar não tive o - como primeiro caractere*/
            else{
                usage(std::string("Argumento desconhecido: ") + arg);
            }
        }
    }
}

/**
 * @brief função que vai gerar a senha
 * 
 * @param run_options que possui quais os grupos vão participar na formação da senha, 
                        e o tamanho que vai ser utilizado para a formação da senha
 * @return Passaword a senha formada
 */
std::string generate_password(RunningOptions& run_options) {
  
    std::string password;
        
    std::vector<unsigned short int> grupovalidos{};
    
    validagrupoativos(run_options, grupovalidos); /*Vou ter o indice de todos os grupos que vão compor a minha senha*/

    //Para caso o usuario não tenha escolhido nenhum grupo, o padrão é o grupo lower
    if(grupovalidos.size() == 0){ 
        //std::cout << " Aviso: voce nao digitou os grupos de caracteres da sua senha, por padrao sera lower " << "\n";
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

    return password;
}


/**
 * @brief função que vai calcular a qualidade da senha, entropia
 * 
 * @param password string que vai ser quantificada/avaliada
 * @return string com a classificação da senha
 */
std::string password_quality(std::string_view password) {
  
  std::set<char> caracteres_distintos(password.begin(), password.end()); /*Função que retorna somente os caractes distinto do intervalo*/

  double quantidade = caracteres_distintos.size(); 

  unsigned int valor_entropia = password.size() * (std::log2(quantidade));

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
  if (run_options.verbose) {
    std::cout << ">>> Password strength: " << password_quality(password) << "\n\n";
  }

  return EXIT_SUCCESS;
}
