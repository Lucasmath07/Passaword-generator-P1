#ifndef FUNCOES_HPP
#define FUNCOES_HPP

#include <cstddef>
#include <string>
#include <vector>
#include <random>

//== Some default values.
constexpr size_t default_pass_length{ 7 };

/// This struct stores the options passed in via CLI.
struct RunningOptions {

  size_t pass_length{ default_pass_length };  
  bool show_password_strength{ false };
  bool force{ false };                  
  bool use_lower{ false };  /*Grupo padrão, mas a ativação só ocorre quando o usuario não escolhe nenhum*/
  bool use_upper{ false };
  bool use_digits{ false };
  bool use_logograms{ false };
  bool use_punctuation{ false };
  bool use_quotes{ false };
  bool use_slashes{ false };
  bool use_math{ false };
  bool use_braces{ false };

  bool verbose{false};
  bool help{false};
};

/**
 * @brief Função responsavel por informar quais grupos vão ser ultilizado para a geração de senha
 * @param RunningOptions const run_options vai servir para verificar os grupos que estão ativos 
 * @param gruposvalidos vector de numeros que vai demarcar os grupos escolhidos cada grupo possui a sua numeração
 */
void validagrupoativos(const RunningOptions& run_options, std::vector<unsigned short int>& grupovalidos);

/**
 * @brief Embaralha aleatoriamente os caracteres da senha
 * @param password A string que vai ser modificada
 * @details Alterar a string de parametro, por conta disso o retorno é void
 */
void permutar(std::string &password);

/**
 * @brief Com base na entropia vai classificar a entropia em niveis como Very weak, Very, Strong, etc...
 * 
 * @param classificador string que vai ser modificar e mandada para a função de calculo de entropia 
 * @param entropia numero que vai servi como base na classificação da entropia
 */
void Classificador_entropia(std::string &classificador, const unsigned int entropia);

/**
 * @brief vai retorna se a string é comporta somente com numeros ou não
 * @param Argumento String que vai server para verificar se o argumento de fato é numerico
 * @return true : Se o argumento passado só tive numero
 * @return false : Se o argumento passado tive algum caractere que não seja numero
 */
bool ValidarArgumentoDeTamanho(const std::string &Argumento);

/**
 * @brief vai preecher o parametro vetor organizado com os caracteres que vai formar a senha
 * 
 * @param vetor_organizado vai guarda os caracteres do grupo selecionar 
 * @param grupo_validos vector que possui a numeração de cada grupo
 */
void seleciona_caracteres(std::vector<std::string>& vetor_organizado, std::vector< unsigned short int >& grupo_validos);

/**
 * @brief Vai selecionar o caractere que vai contribuir para a formação da senha
 * @param grupo caracteres que podem ser selecionados
 * @param gen numero aleatorio
 * @return cacractere que vai compor a senha
 */
char escolher_caractere(std::string& grupo, std::mt19937& gen);

/**
 * @brief Função que vai gerar a senha com base nas escolhas feitas anteriomente
 * @param vetor_caracteres vetor que contem os caracteres que vai compor a senha
 * @param run_options struct que há se o usuario escolher determinado grupo de caractere
 * @return string senha
 */
std::string controlar_caracteres(std::vector<std::string> &vetor_caracteres, RunningOptions& run_options);

#endif 