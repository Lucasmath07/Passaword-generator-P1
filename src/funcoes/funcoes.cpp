#include <cctype>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <string>
#include <random>
#include <algorithm>
#include <chrono>
#include "funcoes.hpp"

template<typename Iterator>
typename std::iterator_traits<Iterator>::value_type
range_aleatorio(Iterator first, Iterator last) {
    // 1. Calcula a distância (número de elementos) entre os dois iteradores.
    auto distance = std::distance(first, last);

    // 2. Cria um gerador de números aleatórios de alta qualidade.
    //    std::random_device é usado para obter uma "semente" verdadeiramente aleatória.
    std::random_device rd;
    std::mt19937 generator(rd()); // Mersenne Twister engine, um padrão de alta qualidade

    // 3. Cria uma distribuição uniforme que gerará um número entre 0 e (distância - 1).
    std::uniform_int_distribution<long> distribution(0, distance - 1);

    // 4. Gera o índice aleatório (deslocamento a partir do início).
    long random_offset = distribution(generator);

    // 5. Avança o iterador 'first' pelo deslocamento sorteado.
    std::advance(first, random_offset);

   
    return *first;

}

void validagrupoativos(const RunningOptions& run_options, std::vector<unsigned short int>& grupovalidos)
{ 
    if (run_options.use_lower) grupovalidos.push_back(0);
    if (run_options.use_upper) grupovalidos.push_back(1);       
    if (run_options.use_digits) grupovalidos.push_back(2);      
    if (run_options.use_logograms) grupovalidos.push_back(3);   
    if (run_options.use_punctuation) grupovalidos.push_back(4);
    if (run_options.use_quotes) grupovalidos.push_back(5);
    if (run_options.use_slashes) grupovalidos.push_back(6);
    if (run_options.use_math) grupovalidos.push_back(7);
    if (run_options.use_braces) grupovalidos.push_back(8);
}

void permutar(std::string &password)
{
    std::random_device rd; ///obtém a semente

    std::mt19937 g(rd()); ///gerador de numero aleatorio

    std::shuffle(password.begin(),password.end() , g);

}

void Classificador_entropia(std::string &classificador, const unsigned short int entropia)
{
  if(entropia <= 25)
  { 
    classificador = "Very weak.";
  }
  else if(entropia <= 45 )
  {
    classificador = "Weak."; 
  }
  else if(entropia <= 80)
  {
    classificador = "Good.";
  }
  else if(entropia <= 100)
  {
    classificador = "Strong.";
  }
  else 
  {
    classificador = "Very strong.";
  }
  
  classificador += "\n Entropia: " + std::to_string(entropia);
}

bool ValidarArgumentoDeTamanho(const std::string &Argumento)
{

  for(size_t i = 0; Argumento.length() > i; i++)
  {
    if(!std::isdigit(Argumento[i]))
    {
      return false;
    }
  }

  return true;
}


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
          //std::cout << ">>> Aviso: Todos os caracteres únicos foram usados. Reutilizando...\n"; //para teste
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