# Skull Hunter

Skull Hunter é um jogo 2D desenvolvido em C++ utilizando a biblioteca Allegro 5 como projeto acadêmico para a disciplina de Computação Gráfica. O objetivo principal do projeto é demonstrar a implementação de conceitos fundamentais de programação de jogos, incluindo renderização por tiles, múltiplas camadas de mapa, detecção de colisões, sistema de iluminação dinâmica e organização orientada a objetos.

O projeto possui finalidade exclusivamente educacional, não sendo destinado ao desenvolvimento comercial. Seu foco está na experimentação de técnicas comuns em motores de jogos 2D utilizando apenas C++ e Allegro, sem o auxílio de engines como Unity, Godot ou Unreal.

## Funcionalidades

O jogo implementa os seguintes recursos:

Renderização baseada em Tilemaps.
Mapas organizados em múltiplas camadas independentes.
Sistema de colisão por hitbox.
Sistema de coleta de itens.
Inventário visual.
Dois personagens jogáveis simultaneamente.
Sistema de iluminação dinâmica.
Portal de saída desbloqueado após coletar todas as relíquias.
Patrulhamento, perseguição e desvio de obstáculos.
Estrutura orientada a objetos em C++.


# História e Objetivo do jogo

Dois Necromancers encontram-se presos em uma antiga catacumba. Seu objetivo é coletar 5 Skull Coins espalhadas pelo mapa para ativar o portal de saída e retornar para o inferno. Entretanto, para isso, devem evitar os fantasmas que patrulham o cenário.
Durante a exploração também podem ser encontradas Tochas, responsáveis por aumentar o raio de iluminação do personagem, permitindo visualizar uma área maior do mapa.

A partida termina quando ambos os personagens são eliminados ou conseguem escapar pelo portal.

## Controles

**Jogador 1**
Tecla	Movimento  
W	Cima  
A	Esquerda  
S	Baixo  
D	Direita  


**Jogador 2**
Tecla	Movimento  
↑	Cima  
←	Esquerda  
↓	Baixo  
→	Direita  

# Estrutura do mapa

O motor do jogo foi desenvolvido para trabalhar com camadas independentes, permitindo separar a lógica da renderização.
Cada mapa é composto por cinco arquivos CSV:

mapa_Visual.csv  
mapa_Colisao.csv  
mapa_Decoracao.csv  
mapa_Coletaveis.csv  
mapa_Entidades.csv


Cada camada possui uma responsabilidade específica.

## Visual

Contém o piso e as paredes que formam a aparência principal do cenário.

## Colisão

Define quais posições bloqueiam o movimento das entidades.
Esta camada não é desenhada, sendo utilizada exclusivamente pela lógica do jogo.

## Decoração

Objetos puramente visuais, como estátuas e outros elementos decorativos.

## Coletáveis

Itens que podem ser coletados durante a partida.
Atualmente são utilizados:

Skull Coins  
Tochas  

## Entidades

Define as posições iniciais das entidades do jogo, como:

Personagem 1  
Personagem 2  
Fantasmas  
Portal

# Criando mapas personalizados

O projeto foi desenvolvido para que novos mapas possam ser criados sem necessidade de modificar o código-fonte.
Caso o usuário possua o editor Tiled, é possível criar seus próprios cenários.
Para isso é necessário:

utilizar os mesmos tiles presentes na pasta do projeto;
manter a organização em cinco camadas (Visual, Colisão, Decoração, Coletáveis e Entidades);
exportar cada camada como um arquivo CSV;
substituir os arquivos existentes na pasta do jogo pelos novos mapas.

Desde que essa estrutura seja respeitada, o motor utilizará automaticamente o novo cenário, mantendo corretamente:

renderização;
colisões;
sistema de iluminação;
posicionamento das entidades;
coleta de itens;

# Sistema de Iluminação

O jogo implementa um sistema de iluminação dinâmica baseado no raio de visão dos personagens.
Ao invés de desenhar toda a cena e aplicar uma máscara escura, o motor desenha apenas os tiles localizados dentro do raio de iluminação de cada personagem.
Essa abordagem possui duas vantagens principais:

implementação simples;
menor quantidade de elementos desenhados por quadro.

O raio de iluminação aumenta conforme o personagem coleta tochas espalhadas pelo cenário.

# Comportamento dos Fantasmas

**Patrulhando**
movimentação aleatória pelo cenário;

**Perseguindo**
aproximação do jogador mais próximo dentro do raio de detecção;

**Desviando**
comportamento temporário utilizado quando o inimigo permanece preso em obstáculos.


## Organização do código

O projeto encontra-se organizado em módulos independentes.

Assets  
Constantes  
TiposTiles  
Mapa  
Entidade  
Personagem  
Inimigo  
Portal  
main

A classe Entidade concentra atributos comuns às entidades do jogo, enquanto Personagem, Inimigo e Portal especializam seus respectivos comportamentos.

# Dependências

Para compilar o projeto são necessários:
C++
Allegro 5

O executável também depende das DLLs da biblioteca Allegro presentes na pasta do projeto.

**Importante:** diferentes instalações da Allegro podem utilizar versões distintas da biblioteca dinâmica **allegro_monolith-5.2.dll**. Caso o executável não seja iniciado em outro computador, pode ser necessário substituir essa DLL pela versão correspondente à instalação local da Allegro utilizada na compilação.


# Objetivos educacionais

Este projeto foi desenvolvido com o propósito de consolidar conhecimentos sobre:

Programação orientada a objetos em C++;
Manipulação de arquivos CSV;
Estruturas de dados;
Renderização utilizando Tilemaps;
Detecção de colisões;
Organização modular de projetos em C++;
Utilização da biblioteca Allegro 5.Jogador 1
