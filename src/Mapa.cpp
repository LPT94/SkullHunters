#include "Mapa.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
//#include "Constantes.h"

Mapa::Mapa():
        colisoes{{0}}, visual{{0}}, decoracao{{0}}, coletaveis{{0}}, entidades{{0}}, skulls(0) {}

void Mapa::carregarCamada(const string& arquivo, unsigned char mapa[LINHAS][COLUNAS]){

    ifstream arq(arquivo);

    if(!arq.is_open())
    {
        cout << "Erro ao abrir mapa!" << endl;
        return;
    }

    string linha;
    int i = 0;

    while(getline(arq, linha) && i < LINHAS)
    {
        stringstream ss(linha);
        string valor;
        int j = 0;

        while(getline(ss, valor, ',') && j < COLUNAS)
        {
            mapa[i][j] = static_cast<unsigned char>(stoi(valor));
            j++;
        }
        i++;
    }
    arq.close();
}

void Mapa::carregarMapa(){
    carregarCamada(PATH_COLISAO, colisoes);
    carregarCamada(PATH_VISUAL, visual);
    carregarCamada(PATH_DECORACAO, decoracao);
    carregarCamada(PATH_COLETAVEIS, coletaveis);
    carregarCamada(PATH_ENTIDADES, entidades);
}
