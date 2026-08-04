#include "Personagem.h"
#include "Mapa.h"
#include "TiposTiles.h"
//#include "Constantes.h"

Personagem::Personagem():
        Entidade(), inventariox(0), inventarioy(0), itensInventario(0), raioLuz(0) {}

void Personagem::setPersonagem(ALLEGRO_BITMAP *tile, int py, int px, bool vis, int inventarioX, int inventarioY){
    setEntidade(tile, py, px, vis);
    velocidade = VELOCIDADE_PERSONAGEM;
    inventariox = inventarioX;
    inventarioy = inventarioY;
    itensInventario = 0;
    raioLuz = 3;
}

//getters
int Personagem::getInvetarioX () const {return this->inventariox;}
int Personagem::getInvetarioY () const {return this->inventarioy;}
int Personagem::getItensInventario () const {return this->itensInventario;}
float Personagem::getRaioLuz () const {return this->raioLuz;}

void Personagem::coletaItem(int y, int x, unsigned char item, Mapa& MP){

    MP.coletaveis[inventarioy][inventariox]=item;
    if(item==MOEDA){
        MP.skulls++;
    }
    else{
        raioLuz += 2;
    }
    MP.coletaveis[y][x] = 255;         //retira o coletavel do mapa

    itensInventario++;              //incrementa numero de elementos do invetario
    inventariox++;                  //incrementa a coluna do invetarip

    if(itensInventario==10){        //se invetario chegou no fim da coluna vai para linha de baixo
        inventariox -= 10;
        inventarioy++;
    }
}

void Personagem::colisaoItens(int colE, int colD, int linS, int linI, Mapa &MP){

    if(itensInventario==MAX_ITENS_INVENTARIO) return;

    unsigned char a = MP.coletaveis[linS][colE],
                  b = MP.coletaveis[linS][colD],
                  c = MP.coletaveis[linI][colE],
                  d = MP.coletaveis[linI][colD];

    if(a!=255){
        coletaItem(linS, colE, a, MP);
    }
    else if(b!=255){
        coletaItem(linS, colD, b, MP);
    }
    else if(c!=255){
        coletaItem(linI, colE, c, MP);
    }
    else if(d!= 255){
        coletaItem(linI, colD, d, MP);
    }
}

void Personagem::moverX(float dx, Mapa &MP){

    float novoX = x + dx * velocidade;

    int colE = colEsq(novoX);
    int colD = colDir(novoX);
    int linS = linSup(y);
    int linI = linInf(y);

    if(!colisaoParede(colE, colD, linS, linI, MP)){
        x = novoX;
        colisaoItens(colE, colD, linS, linI, MP);
    }
}

void Personagem::moverY(float dy, Mapa &MP){

    float novoY = y + dy * velocidade;

    int colE = colEsq(x);
    int colD = colDir(x);
    int linS = linSup(novoY);
    int linI = linInf(novoY);

    if(!colisaoParede(colE, colD, linS, linI, MP)){
        y = novoY;
        colisaoItens(colE, colD, linS, linI, MP);
    }
}
