#ifndef CONSTANTES_H
    #define CONSTANTES_H
    #include <string>
    using namespace std;

/*------------CONSTANTES GRAFICAS ----------------*/
const int TILE_PIXEL = 32;
const int HITBOX = 25;
const int HITBOX_OFFSET = 4;

/*------------CONSTANTES PARA ESCALAS--------------*/
const float ESCALA_GRANDE = 1.0f;
const float ESCALA_PEQUENA = 0.82f;
extern float escala;
extern float tileSize;

/*-------------CONSTANTES MAPAS -------------------*/
const int LINHAS = 30;
const int COLUNAS = 50;

/*------------CONSTANTES GLOBAIS-------------------*/
const int MAX_INIMIGOS = 50;
const int MAX_TILES = 50;
const float VELOCIDADE_PERSONAGEM = 0.3;
const float VELOCIDADE_INIMIGO = 0.23;
const int MAX_ITENS_INVENTARIO = 20;

/*--------------- PATHS -------------------------*/
const string PATH_COLISAO = "assets/mapas/Mapa_Colisao.csv";
const string PATH_VISUAL = "assets/mapas/mapa_Visual.csv";
const string PATH_DECORACAO = "assets/mapas/mapa_Decoracao.csv";
const string PATH_COLETAVEIS = "assets/mapas/mapa_Coletaveis.csv";
const string PATH_ENTIDADES = "assets/mapas/mapa_Entidades.csv";


#endif
