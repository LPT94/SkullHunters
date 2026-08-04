#include <allegro.h>                    //biblioteca geral do allegro
#include <allegro_primitives.h>         //biblioteca para primitivos
#include <allegro5/allegro_image.h>     //biblioteca para carregar imagens
#include <iostream>
using namespace std;
#include "Mapa.h"
#include "TiposTiles.h"
#include "Entidade.h"
#include "Personagem.h"
#include "Inimigo.h"
#include "Assets.h"


/*---------- VARIAVEIS ALLEGRO ---------------------*/
ALLEGRO_DISPLAY *window = NULL;             //ponteiro para o buffer da janela
ALLEGRO_EVENT_QUEUE *fEventos = NULL;       //ponteiro para fila de eventos
ALLEGRO_EVENT evento;                       //variável do evento

/*--------------TECLAS MOVIMENTOS-------------------*/
float ADSW[4]={0.0,0.0,0.0,0.0};   //ADSW
float ARROWS[4]={0.0,0.0,0.0,0.0}; //ARROWS


/*--------------------------FUNCOES-----------------------------*/
void inicializaAllegro();
void desenhaMapa(ALLEGRO_BITMAP *tiles[MAX_TILES], unsigned char mapa[LINHAS][COLUNAS], const Personagem &P1, const Personagem &P2);
void atualizaEvento(ALLEGRO_EVENT *evento);
void criarEntidades(Entidade &Pt, Personagem &P1, Personagem &P2, ListaInimigos &Inimigos, ALLEGRO_BITMAP *tiles[MAX_TILES], const Mapa &MP);
/*----------------------------------MAIN----------------------------------*/
int main(int argc, char **argv) {

    inicializaAllegro();

    /*-------TILES------*/
    Assets AssetsTiles;
    AssetsTiles.carregar();

    /*------MAPA -------*/
    Mapa MP;
    MP.carregarMapa();

    /*---- OBJETOS ------*/
    Entidade Pt;
    Personagem P1, P2;
    ListaInimigos Inimigos;

    /*-----------------CARREGA AS ENTIDADES-------------*/

    criarEntidades(Pt, P1, P2, Inimigos, AssetsTiles.tiles, MP);

    /*----------------------------LOOP DO MAPA---------------------------*/
    while(true){

          al_wait_for_event_timed(fEventos, &evento,  0.001);

          al_clear_to_color(al_map_rgb(0,0,0));         //limpa tela
          desenhaMapa(AssetsTiles.tiles, MP.visual, P1, P2);                   //desenha tiles do mapa
          desenhaMapa(AssetsTiles.tiles, MP.decoracao, P1, P2);
          desenhaMapa(AssetsTiles.tiles, MP.coletaveis, P1, P2);                //desenha tiles decoracao

          atualizaEvento(&evento);                                   //atualiza os eventos

          if(P1.getVisivel()){
                P1.moverX(ADSW[1]-ADSW[0], MP);               //move personagem 1
                P1.moverY(ADSW[2]-ADSW[3], MP);
                P1.desenha();
          }

          if(P2.getVisivel()){
                P2.moverX(ARROWS[3]-ARROWS[2], MP);     //move personagem 2
                P2.moverY(ARROWS[1]-ARROWS[0], MP);
                P2.desenha();
          }

          for(int i=0; i<Inimigos.qtd; i++){
            float dx, dy, d;
            Personagem *alvo = Inimigos.inimigo[i].alvoMaisProximo(P1, P2);
            if(alvo == nullptr) break;
            Inimigos.inimigo[i].detecta(*alvo, dx, dy, d);
            switch(Inimigos.inimigo[i].getEstado()){
                case PERSEGUINDO: Inimigos.inimigo[i].perseguir(dx, dy, d, MP); break;
                case PATRULHANDO: Inimigos.inimigo[i].patrulha(MP); break;
                case DESVIANDO: Inimigos.inimigo[i].desvia(MP); break;
            }
            if(Inimigos.inimigo[i].colisaoPersonagem(P1)){
                P1.setVisivel(false);
            }
            if(Inimigos.inimigo[i].colisaoPersonagem(P2)){
                P2.setVisivel(false);
            }
            Inimigos.inimigo[i].desenha(P1, P2);
          }

          if(MP.skulls == 5){
            Pt.setVisivel(true);
            Pt.desenha();
            if(P1.getVisivel() && Pt.colisaoPersonagem(P1)){
                P1.setVisivel(false);
                cout << "Player 1 conseguiu retornar para as trevas!" << endl;
            }
            if(P2.getVisivel() && Pt.colisaoPersonagem(P2)){
                P2.setVisivel(false);
                cout << "Player 2 conseguiu retornar para as trevas!" << endl;
            }
          }

          if(!P1.getVisivel() && !P2.getVisivel()) {
                break;
          }

          al_flip_display(); //exibe o buffer da janela
    }

    AssetsTiles.destruir();
    cout << "GAME OVER!";

    return 0;
}

void inicializaAllegro(){
    /*--------------------------INICIALIZACOES---------------------------*/

    al_init(); 										//inicialização da alergo
    al_init_primitives_addon(); 					//inicializa figuras primitivas
    al_init_image_addon();
    al_install_keyboard();                          //inicializa 'captador' de eventos de keyboard

    fEventos = al_create_event_queue();             //inicializa fila de eventos

    al_register_event_source(fEventos, al_get_keyboard_event_source());     //insere eventos de keyboard na fila

    int larguraTela = COLUNAS * tileSize;                   //para ajustar largura de acordo com tamanho da tela (para monitores menores que 1600 x 960)
    int alturaTela  = LINHAS * tileSize;                    //para ajustar altura de acordo com tamanho da tela (para monitores menores que 1600 x 960)

    al_set_new_display_flags(ALLEGRO_FULLSCREEN_WINDOW);    //FULL_SCREEN mode

    window = al_create_display(larguraTela, alturaTela); 			//cria o buffer da janela 1600 x 960
}

void desenhaMapa(ALLEGRO_BITMAP *tiles[MAX_TILES], unsigned char mapa[LINHAS][COLUNAS], const Personagem &P1, const Personagem &P2){

    float p1TileX = P1.getX() / TILE_PIXEL,
          p1TileY = P1.getY() / TILE_PIXEL,
          P2TileX = P2.getX() / TILE_PIXEL,
          P2TileY = P2.getY() / TILE_PIXEL;

    for(int i=0; i<LINHAS; i++){
        for(int j=0; j<COLUNAS; j++){
            unsigned char tile = mapa[i][j];

            if(tile != 255 && tiles[tile] != NULL ){

                if(i>25){
                    al_draw_scaled_bitmap(tiles[tile], 0, 0, TILE_PIXEL, TILE_PIXEL, j*tileSize, i*tileSize,tileSize,tileSize, 0);
                }
                else{
                    if(P1.getVisivel()){
                        float dx = j - p1TileX;
                        float dy = i - p1TileY;
                        float raioLuz1 = P1.getRaioLuz();

                        if(dx*dx + dy*dy <= raioLuz1 * raioLuz1){
                            al_draw_scaled_bitmap(tiles[tile], 0, 0, TILE_PIXEL, TILE_PIXEL, j*tileSize, i*tileSize,tileSize,tileSize, 0);
                        }
                    }

                    if(P2.getVisivel()){
                        float dx = j - P2TileX;
                        float dy = i - P2TileY;
                        float raioLuz2 = P2.getRaioLuz();

                        if(dx*dx + dy*dy <= raioLuz2 * raioLuz2){
                            al_draw_scaled_bitmap(tiles[tile], 0, 0, TILE_PIXEL, TILE_PIXEL, j*tileSize, i*tileSize,tileSize,tileSize, 0);
                        }
                    }
                }
            }
        }
    }
}

void atualizaEvento(ALLEGRO_EVENT *evento){

    if (evento->type == ALLEGRO_EVENT_KEY_DOWN){
        if (evento->keyboard.keycode == ALLEGRO_KEY_A) {
        ADSW[0]=1;                                      //TODO: VELOCIDADES
        }
        if (evento->keyboard.keycode == ALLEGRO_KEY_D) {
        ADSW[1]=1;
        }
        if (evento->keyboard.keycode == ALLEGRO_KEY_S) {
        ADSW[2]=1;
        }
        if (evento->keyboard.keycode == ALLEGRO_KEY_W) {
        ADSW[3]=1;
        }
        if (evento->keyboard.keycode == ALLEGRO_KEY_UP){
        ARROWS[0]=1;
        }
        if (evento->keyboard.keycode == ALLEGRO_KEY_DOWN){
        ARROWS[1]=1;
        }
        if (evento->keyboard.keycode == ALLEGRO_KEY_LEFT){
        ARROWS[2]=1;
        }
        if (evento->keyboard.keycode == ALLEGRO_KEY_RIGHT){
        ARROWS[3]=1;
        }
    }
    if (evento->type == ALLEGRO_EVENT_KEY_UP){
        if (evento->keyboard.keycode == ALLEGRO_KEY_A) {
        ADSW[0]=0.0;
        }
        if (evento->keyboard.keycode == ALLEGRO_KEY_D) {
        ADSW[1]=0.0;
        }
        if (evento->keyboard.keycode == ALLEGRO_KEY_S) {
        ADSW[2]=0.0;
        }
        if (evento->keyboard.keycode == ALLEGRO_KEY_W) {
        ADSW[3]=0.0;
        }
        if (evento->keyboard.keycode == ALLEGRO_KEY_UP){
        ARROWS[0]=0.0;
        }
        if (evento->keyboard.keycode == ALLEGRO_KEY_DOWN){
        ARROWS[1]=0.0;
        }
        if (evento->keyboard.keycode == ALLEGRO_KEY_LEFT){
        ARROWS[2]=0.0;
        }
        if (evento->keyboard.keycode == ALLEGRO_KEY_RIGHT){
        ARROWS[3]=0.0;
        }
    }
}

void criarEntidades(Entidade &Pt, Personagem &P1, Personagem &P2, ListaInimigos &I, ALLEGRO_BITMAP *tiles[MAX_TILES], const Mapa& MP){

    for(int i=0; i<LINHAS; i++){
        for(int j=0; j<COLUNAS; j++){
            if(MP.entidades[i][j] != 255){
                if(MP.entidades[i][j] == PORTAL0){
                    Pt.setEntidade(tiles[PORTAL0], i, j, false);
                }
                else if(MP.entidades[i][j] == PERSONAGEM1){
                    P1.setPersonagem(tiles[PERSONAGEM1], i, j, true, 3, 27);
                }
                else if(MP.entidades[i][j] == PERSONAGEM2){
                    P2.setPersonagem(tiles[PERSONAGEM2], i, j, true, 37, 27);
                }
                else if(MP.entidades[i][j] == FANTASMA){
                    I.inimigo[I.qtd].setInimigo(tiles[FANTASMA], i, j, true);
                    I.qtd++;
                }
            }
        }
    }
}
