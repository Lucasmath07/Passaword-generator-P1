#include <cmath>
#include <string>
#include <random>
#include <algorithm>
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
    //std::fill(grupovalidos.begin(), grupovalidos.end());
  
    if (run_options.use_lower) grupovalidos.push_back(0);
    if (run_options.use_upper) grupovalidos.push_back(1);       
    if (run_options.use_digits) grupovalidos.push_back(2);      
    if (run_options.use_logograms) grupovalidos.push_back(3);   
    if (run_options.use_punctuation) grupovalidos.push_back(4);
    if (run_options.use_quotes) grupovalidos.push_back(5);
    if (run_options.use_slashes) grupovalidos.push_back(6);
    if (run_options.use_math) grupovalidos.push_back(7);
    if (run_options.use_braces) grupovalidos.push_back(8);
  
    /* for(unsigned short int i = 0; run_options.arr.size() > i; i++ )
      {
        if(run_options.arr[i])
        {
          grupovalidos.push_back(i);
        }
      }
        */
}

void sortear()
{
//TODO:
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
  else 
  {
    classificador = "Very strong";
  }
}