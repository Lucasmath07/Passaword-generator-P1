#include <cmath>
#include <string>
#include <random>
#include <algorithm>
#include "funcoes.hpp"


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

void validagrupoativos(const RunningOptions& run_options, std::vector<int>& grupovalidos)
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