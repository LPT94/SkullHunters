#ifndef PERSONAGEM_H
	#define PERSONAGEM_H
	#include "Entidade.h"


class Personagem: public Entidade{

private:
    //float x, y, velocidade;
    //ALLEGRO_BITMAP *img;
    //bool visivel;
    int inventariox, inventarioy;
    int itensInventario;
    float raioLuz;

public:

    Personagem();
    void setPersonagem(ALLEGRO_BITMAP *tile, int py, int px, bool vis, int inventarioX, int inventarioY);

    //getters
    int getInvetarioX () const;
    int getInvetarioY () const;
    int getItensInventario () const;
    float getRaioLuz () const;

    void coletaItem(int y, int x, unsigned char item, Mapa& MP);
    void colisaoItens(int colE, int colD, int linS, int linI, Mapa &MP);

    void moverX(float dx, Mapa &MP);
    void moverY(float dy, Mapa &MP);
};

#endif
