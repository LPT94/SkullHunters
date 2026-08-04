#ifndef MAPA_H
	#define MAPA_H
    #include "Constantes.h"
    #include <string>
    using namespace std;

class Mapa{

public:
    unsigned char colisoes[LINHAS][COLUNAS];
    unsigned char visual[LINHAS][COLUNAS];
    unsigned char decoracao[LINHAS][COLUNAS];
    unsigned char coletaveis[LINHAS][COLUNAS];
    unsigned char entidades[LINHAS][COLUNAS];
    int skulls;

    Mapa();

    void carregarCamada(const string& arquivo, unsigned char mapa[LINHAS][COLUNAS]);

    void carregarMapa();

};
#endif
