# Introduction

O Password Generator é um programa que promete aos seus usuários a criação de uma senha com base em suas escolhas. Essas escolhas podem ser o tamanho e os grupos de caracteres. Caso o usuário não escolha nenhum grupo, o programa irá gerar uma senha somente com letras minúsculas. Nosso programa promete ser fiel às escolhas do usuário.

# Author(s)

Nome: Gabriel Santa Rosa
Email: gabriel.santa.709@ufrn.edu.br

Nome: Lucas Matheus Ferreita da Rocha
Email: lucas.mat.ferr.roch@gmail.com

# Problems found or limitations

O primeiro problema que enfrentamos foi validar os argumentos passado pelo usuario, no primeiro momento de analise, a gente 'dificultou' o problema, pensamos variais maneira de validar os parametros, e isso fez a gente demorar bastente a começar a inplementar o resto do programa, então escolhemos fazer da maneira mais obvia, e validar cada passagem de argumento.

O gerador de senha é limitados ao grupos de caracteres, não podendo gerar senha com caracteres distintos dos grupos originais, poderiamos aumentar a diversidade aumentando os grupos de caracteres, por exemplo: caractetes do alfabeto russo, chines, grego.

# Grading

Preencha os itens que você implementou, indicando qual a nota esperada para cada item.

| Item                                             | Valor máximo | Valor esperado |
| ------------------------------------------------ | :----------: | :------------: |
| Interface de acordo com o especificado           |      20      |       20       |
| Seleciona caracteres dos grupos adequadamente    |      15      |       15       |
| Apresenta a tela de ajuda quando solicitado      |      5       |        5       |
| Trata os erros de entrada corretamente           |      12      |       12       |
| Avalia a qualidade da senha com 5 categorias     |      10      |       10       |
| Implementa os 9 grupos de caracteres solicitados |      18      |       18       |
| Utiliza corretamente a aleatoriedade             |      10      |       10       |

# Compiling and Runnig

precisa estar na pasta /src, e executar o seguinte comando.
g++ -o nomedoexecutavel main.cpp funcoes/funcoes.cpp.
Dessa forma vai criar o executavel para a compilação.