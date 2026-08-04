#ifndef INIMIGO_H
    #define INIMIGO_H
    #include "Mapa.h"
    #include "Personagem.h"
    #include "Entidade.h"
    #include "TiposTiles.h"
    #include "Constantes.h"

typedef enum _Estado{

    PATRULHANDO,
    PERSEGUINDO,
    DESVIANDO

}Estado;


class Inimigo: public Entidade{

private:
    //float x, y, velocidade;
    //ALLEGRO_BITMAP *img;
    //bool visivel;

    float dirX, dirY;
    Estado estado;
    float raioDeteccao;
    int tempoPatrulha;
    int tempoDesvio;
    int tempoTravado;

public:
    Inimigo();

    void setInimigo(ALLEGRO_BITMAP *tile, int py, int px, bool vis);

    //getters
    Estado getEstado();

    void mover(float dx, float dy, const Mapa &MP);

    bool conseguiuMover(float dx, float dy, const Mapa &MP);

    void desenha(const Personagem &P1, const Personagem &P2);


    /*-----------------COMPORTAMENTO FANTASMA----------------*/
    void sorteiaDir();

    float calculaDistancia(const Personagem &P);

    Personagem* alvoMaisProximo(Personagem &P1, Personagem &P2);

    void detecta(Personagem &Alvo, float &dx, float &dy, float &d);


    void perseguir(float dx, float dy, float d, const Mapa &MP);

    void patrulha(const Mapa &MP);

    void desvia(const Mapa &MP);
};

typedef struct _ListaInimigos{

    Inimigo inimigo[MAX_INIMIGOS];
    int qtd;

}ListaInimigos;

#endif
