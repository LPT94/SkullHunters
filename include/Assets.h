#ifndef ASSETS_H
    #define ASSETS_H
    #include "Constantes.h"

class Assets{

    public:
        ALLEGRO_BITMAP *tiles[MAX_TILES];

        Assets(){
            int i;
            for(i=0; i<MAX_TILES;i++){
                tiles[i] = nullptr;
            }
        }

        void carregar(){
            tiles[PAREDE0] = al_load_bitmap("assets/tiles/cobble_blood_1_old.png");
            tiles[PAREDE1]  = al_load_bitmap("assets/tiles/cobble_blood_2_old.png");
            tiles[PAREDE2]  = al_load_bitmap("assets/tiles/cobble_blood_3_old.png");
            tiles[PAREDE3]  = al_load_bitmap("assets/tiles/cobble_blood_4_old.png");
            tiles[PAREDE4]  = al_load_bitmap("assets/tiles/cobble_blood_5_old.png");
            tiles[PAREDE5]  = al_load_bitmap("assets/tiles/cobble_blood_6_old.png");
            tiles[PAREDE6]  = al_load_bitmap("assets/tiles/cobble_blood_7_old.png");
            tiles[PAREDE7]  = al_load_bitmap("assets/tiles/cobble_blood_8_old.png");
            tiles[PAREDE8]  = al_load_bitmap("assets/tiles/cobble_blood_9_old.png");
            tiles[PAREDE9]  = al_load_bitmap("assets/tiles/cobble_blood_10_old.png");
            tiles[PAREDE10]  = al_load_bitmap("assets/tiles/cobble_blood_11_old.png");
            tiles[PAREDE11]  = al_load_bitmap("assets/tiles/cobble_blood_12_old.png");
            tiles[PERSONAGEM1]  = al_load_bitmap("assets/tiles/boris_new.png");
            tiles[PERSONAGEM2]  = al_load_bitmap("assets/tiles/zonguldrok_lich_1.png");
            tiles[CHAO0]  = al_load_bitmap("assets/tiles/grey_dirt_0_old.png");
            tiles[CHAO1]  = al_load_bitmap("assets/tiles/grey_dirt_1_old.png");
            tiles[CHAO2]  = al_load_bitmap("assets/tiles/grey_dirt_2_old.png");
            tiles[CHAO3]  = al_load_bitmap("assets/tiles/grey_dirt_3_old.png");
            tiles[CHAO4]  = al_load_bitmap("assets/tiles/grey_dirt_4_old.png");
            tiles[CHAO5]  = al_load_bitmap("assets/tiles/grey_dirt_5_old.png");
            tiles[CHAO6]  = al_load_bitmap("assets/tiles/grey_dirt_6_old.png");
            tiles[CHAO7]  = al_load_bitmap("assets/tiles/grey_dirt_7_old.png");
            tiles[PORTAL0] = al_load_bitmap("assets/tiles/enter_gehenna_1.png");
            tiles[ESTATUA0] = al_load_bitmap("assets/tiles/statue_iron.png");
            tiles[ESTATUA1] = al_load_bitmap("assets/tiles/statue_sword.png");
            tiles[ESTATUA2] = al_load_bitmap("assets/tiles/statue_wraith.png");
            tiles[TOCHA] = al_load_bitmap("assets/tiles/torch_1.png");
            tiles[MOEDA] = al_load_bitmap("assets/tiles/shield_dd1.png");
            tiles[FANTASMA] = al_load_bitmap("assets/tiles/manes.png");
            tiles[INVENTARIO]  = al_load_bitmap("assets/tiles/inventario.png");
            tiles[VAZIO]  = al_load_bitmap("assets/tiles/outmap.png");
        }

        void destruir(){
            for(int i=0;i<MAX_TILES;i++){
                if(tiles[i]) al_destroy_bitmap(tiles[i]);
            }
        }

};
#endif
