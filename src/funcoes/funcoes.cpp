#include <iostream>
#include <string>
#include <random>
#include <algorithm>
#include "funcoes.hpp"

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
  else {
    classificador = "Very strong";
  }

}
