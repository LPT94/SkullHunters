#ifndef ENTIDADE_H
    #define ENTIDADE_H

class Mapa;
struct ALLEGRO_BITMAP;

class Entidade{

protected:
    float x, y, velocidade;
    ALLEGRO_BITMAP *img;
    bool visivel;

public:
    //construtor
    Entidade();

    void setEntidade(ALLEGRO_BITMAP *tile, int py, int px, bool vis);

    //getters
    float getX() const;
    float getY() const;
    bool getVisivel() const;

    //setters
    void setVisivel(bool visivel);

    //metodos auxiliares
    int colEsq(const float x0);
    int colDir(const float x0);
    int linSup(const float y0);
    int linInf(const float y0);

    //colisoes
    bool colisaoPersonagem(const Entidade &P);
    bool colisaoParede(int colE, int colD, int linS, int linI, const Mapa &MP);

    void desenha();

};

#endif
