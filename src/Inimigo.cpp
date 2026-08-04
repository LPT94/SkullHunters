#include "Inimigo.h"
#include <allegro.h>                    //biblioteca geral do allegro
#include <cmath>
#include "Mapa.h"
#include "Personagem.h"
#include "Entidade.h"
#include "TiposTiles.h"
//#include "Constantes.h"

Inimigo::Inimigo():
    Entidade(), dirX(0.0), dirY(0.0), estado(PATRULHANDO), raioDeteccao(0.0), tempoPatrulha(0), tempoDesvio(0), tempoTravado(0){}


void Inimigo::setInimigo(ALLEGRO_BITMAP *tile, int py, int px, bool vis){
    setEntidade(tile, py, px, vis);
    velocidade = VELOCIDADE_INIMIGO;
    estado = PATRULHANDO;
    raioDeteccao = 190.0f;
    dirX = 1;
    dirY = 0;
    tempoPatrulha = 0;
    tempoDesvio = 0;
    tempoTravado = 0;
}

//getters
Estado Inimigo::getEstado() {return this->estado;}

void Inimigo::mover(float dx, float dy, const Mapa &MP){

    float novoX = x + dx * velocidade;
    float novoY = y + dy * velocidade;
    int colE = colEsq(novoX);
    int colD = colDir(novoX);
    int linS = linSup(novoY);
    int linI = linInf(novoY);

    if(!colisaoParede(colE, colD, linS, linI, MP)){
        x = novoX;
        y = novoY;
    }
}

bool Inimigo::conseguiuMover(float dx, float dy, const Mapa &MP){
    float xAntigo = x;
    float yAntigo = y;

    mover(dx,dy, MP);

    return (x != xAntigo || y != yAntigo);
}

void Inimigo::desenha(const Personagem &P1, const Personagem &P2){

    if(visivel) {
        if(P1.getVisivel()){
            float dx = x / TILE_PIXEL - P1.getX() / TILE_PIXEL;
            float dy = y / TILE_PIXEL - P1.getY() / TILE_PIXEL;
            float raioLuz1 = P1.getRaioLuz();

            if(dx*dx+dy*dy <= raioLuz1*raioLuz1){
                al_draw_scaled_bitmap(img, 0, 0, TILE_PIXEL, TILE_PIXEL, x*escala, y*escala, tileSize, tileSize, 0);
            }
        }
        if(P2.getVisivel()){
            float dx = x / TILE_PIXEL - P2.getX() / TILE_PIXEL;
            float dy = y / TILE_PIXEL - P2.getY() / TILE_PIXEL;
            float raioLuz2 = P2.getRaioLuz();

            if(dx*dx+dy*dy <= raioLuz2*raioLuz2){
                al_draw_scaled_bitmap(img, 0, 0, TILE_PIXEL, TILE_PIXEL, x*escala, y*escala, tileSize, tileSize, 0);
            }
        }
    }
}


/*-----------------COMPORTAMENTO FANTASMA----------------*/
void Inimigo::sorteiaDir(){
    int r = rand()%4;
    switch(r){
        case 0:
            dirX = 1;
            dirY = 0;
            break;

        case 1:
            dirX = -1;
            dirY = 0;
            break;

        case 2:
            dirX = 0;
            dirY = 1;
            break;

        case 3:
            dirX = 0;
            dirY = -1;
            break;
    }
}

float Inimigo::calculaDistancia(const Personagem &P){

    float dx = x - P.getX();
    float dy = y - P.getY();

    return sqrt(dx*dx + dy*dy);
}

Personagem* Inimigo::alvoMaisProximo(Personagem &P1, Personagem &P2){
    float d1 = 999999;
    float d2 = 999999;

    if(!P1.getVisivel() && !P2.getVisivel())
        return nullptr;
    if(P1.getVisivel())
        d1 = calculaDistancia(P1);

    if(P2.getVisivel())
        d2 = calculaDistancia(P2);

    return (d1 < d2) ? &P1 : &P2;
}

void Inimigo::detecta(Personagem &Alvo, float &dx, float &dy, float &d){

    if(estado == DESVIANDO) return;

    dx = Alvo.getX() - x;
    dy = Alvo.getY() - y;
    d = sqrt(dx*dx + dy*dy);

    if(d > raioDeteccao){
        estado = PATRULHANDO;
        return;
    }
    estado = PERSEGUINDO;
}


void Inimigo::perseguir(float dx, float dy, float d, const Mapa &MP){

    dx /= d;
    dy /= d;

    if(!conseguiuMover(dx,dy, MP)){

        bool moveu = false;

        if(fabs(dx) > fabs(dy)){
            moveu = conseguiuMover(0, dy*7, MP);
        }
        else{
            moveu = conseguiuMover(dx*7, 0, MP);
        }

        if(moveu){
            tempoTravado = 0;
        }
        else{
            tempoTravado++;

            if(tempoTravado > 150){
                sorteiaDir();
                estado = DESVIANDO;
                tempoTravado = 0;
            }
        }
    }
    else tempoTravado = 0;
}

void Inimigo::patrulha(const Mapa &MP){

    tempoPatrulha++;
    if(!conseguiuMover(dirX, dirY, MP) || tempoPatrulha > 100){
        tempoPatrulha = 0;
        sorteiaDir();
    }
    mover(dirX, dirY, MP);
}

void Inimigo::desvia(const Mapa &MP){

    tempoDesvio++;

    if(!conseguiuMover(dirX, dirY, MP)){
        do{
            sorteiaDir();
        }while (!conseguiuMover(dirX, dirY, MP));
    }

    if(tempoDesvio > 1000){
        estado = PATRULHANDO;
        tempoDesvio = 0;
    }
}

