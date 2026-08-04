#include "Entidade.h"
#include "Mapa.h"
#include "Constantes.h"
#include <allegro_primitives.h>         //biblioteca para primitivos

Entidade::Entidade():
        x(0.0), y(0.0), velocidade(0.0), img(nullptr), visivel(false) {}


void Entidade::setEntidade(ALLEGRO_BITMAP *tile, int py, int px, bool vis){
    x = TILE_PIXEL*px;
    y = TILE_PIXEL*py;
    img = tile;
    visivel = vis;
}

//getters
float Entidade::getX() const {return this->x;}
float Entidade::getY() const {return this->y;}
bool Entidade::getVisivel() const {return this->visivel;}

//setters
void Entidade::setVisivel(bool visivel) {this->visivel = visivel;}

bool Entidade::colisaoPersonagem(const Entidade &P){
    return (
    x + HITBOX_OFFSET < P.getX() + HITBOX_OFFSET + HITBOX &&
    x + HITBOX_OFFSET + HITBOX  > P.getX() + HITBOX_OFFSET &&
    y + HITBOX_OFFSET  < P.getY() + HITBOX_OFFSET + HITBOX &&
    y + HITBOX_OFFSET + HITBOX   > P.getY() + HITBOX_OFFSET
    );
}
int Entidade::colEsq(const float x0){
    int x1 = x0 + HITBOX_OFFSET;
    return x1 / TILE_PIXEL;
}

int Entidade::colDir(const float x0){
    int x1 = x0 + HITBOX;
    return x1  / TILE_PIXEL;
}

int Entidade::linSup(const float y0) {
    int y1 = y0 + HITBOX_OFFSET;
    return y1 / TILE_PIXEL;
}
int Entidade::linInf(const float y0){
    int y1 = y0 + HITBOX;
    return y1 / TILE_PIXEL;
}

bool Entidade::colisaoParede(int colE, int colD, int linS, int linI, const Mapa &MP){
    if(colE < 0 || colD >= COLUNAS || linS < 0 || linI >= LINHAS)return true;

    return (MP.colisoes[linS][colE] != 255 || MP.colisoes[linS][colD] != 255 ||
             MP.colisoes[linI][colE] != 255 || MP.colisoes[linI][colD] != 255);
}

void Entidade::desenha(){
    if(visivel) {
        al_draw_scaled_bitmap(img, 0, 0, TILE_PIXEL, TILE_PIXEL, x*escala, y*escala, tileSize, tileSize, 0);
    }
}
