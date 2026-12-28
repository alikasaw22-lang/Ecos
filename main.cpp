#include "bn_core.h"
#include "bn_keypad.h"
#include "bn_regular_bg_ptr.h"
#include "bn_sprite_ptr.h"
#include "bn_sprite_items_protagonist.h"
#include "bn_regular_bg_items_house_map.h"
#include "bn_sprite_text_generator.h"
#include "bn_sprite_items_fixed_8x8_font.h"
#include "bn_vector.h"

namespace
{
    constexpr int SCREEN_LEFT = -120;
    constexpr int SCREEN_RIGHT = 120;
    constexpr int SCREEN_TOP = -80;
    constexpr int SCREEN_BOTTOM = 80;

    // Colisão simples por regiões. Coordenadas em pixels relativos ao centro da tela.
    bool blocked(int x, int y)
    {
        // Limites externos
        if(x < -108 || x > 108 || y < -68 || y > 68)
        {
            return true;
        }

        // Paredes verticais e horizontais, com aberturas para portas.
        if(x >= -15 && x <= -9 && y >= -72 && y < -32) return true;
        if(x >= -15 && x <= -9 && y > -24 && y < 11) return true;
        if(y >= 2 && y <= 8 && x >= -112 && x < -33) return true;
        if(y >= 2 && y <= 8 && x > -24 && x < 46) return true;
        if(x >= 54 && x <= 60 && y >= -72 && y < -20) return true;
        if(x >= 54 && x <= 60 && y > -12 && y < 72) return true;
        if(y >= -18 && y <= -12 && x >= 60 && x < 112) return true;
        if(x >= 48 && x <= 54 && y > 11 && y < 72) return true;

        return false;
    }

    struct clue
    {
        int x;
        int y;
        const char* title;
        const char* line1;
        const char* line2;
    };

    constexpr clue CLUES[] = {
        {-72, -25, "FOTOGRAFIA", "Ha cinco pessoas na foto.", "A familia sempre teve quatro."},
        { 83, -38, "A MESA", "Quatro pratos usados...", "e um quinto lugar preparado."},
        {-71,  52, "ANOTACAO", "Circuito sem alimentacao.", "Roberto escreveu: 03h17."},
        { 18,  30, "DIARIO", "Marina: 'ele imita meu pai'.", "A letra treme no fim."},
        { 25,  -3, "CORREDOR", "O ar aqui parece mais frio.", "Ha marcas no papel de parede."},
        { 77,  19, "QUADRO ELETRICO", "Um fio segue para dentro", "de uma parede sem conduites."}
    };

    bn::sprite_text_generator text_generator(bn::sprite_items::fixed_8x8_font);
    bn::vector<bn::sprite_ptr, 32> text_sprites;

    void show_text(const char* a, const char* b, const char* c)
    {
        text_sprites.clear();
        text_generator.generate(-112, 51, a, text_sprites);
        text_generator.generate(-112, 61, b, text_sprites);
        text_generator.generate(-112, 71, c, text_sprites);
    }
}

int main()
{
    bn::core::init();

    bn::regular_bg_ptr house = bn::regular_bg_items::house_map.create_bg(0, 0);
    bn::sprite_ptr player = bn::sprite_items::protagonist.create_sprite(-90, -48);
    player.set_z_order(-10);

    int px = -90;
    int py = -48;
    int facing_x = 0;
    int facing_y = 1;
    int discovered = 0;
    bool showing_clue = false;

    show_text("SANTA AUGUSTA - 17/08/2004", "A casa dos Moreira esta quieta.", "A: investigar   START: fechar");

    while(true)
    {
        int dx = 0;
        int dy = 0;
        if(bn::keypad::left_held())  { dx -= 1; facing_x = -1; facing_y = 0; }
        if(bn::keypad::right_held()) { dx += 1; facing_x = 1; facing_y = 0; }
        if(bn::keypad::up_held())    { dy -= 1; facing_x = 0; facing_y = -1; }
        if(bn::keypad::down_held())  { dy += 1; facing_x = 0; facing_y = 1; }

        int speed = bn::keypad::b_held() ? 2 : 1;
        int nx = px + dx * speed;
        int ny = py + dy * speed;

        if(! blocked(nx, py)) px = nx;
        if(! blocked(px, ny)) py = ny;
        player.set_position(px, py);

        if(bn::keypad::a_pressed())
        {
            bool found = false;
            for(const clue& item : CLUES)
            {
                int ox = item.x - px;
                int oy = item.y - py;
                if(ox * ox + oy * oy < 24 * 24)
                {
                    show_text(item.title, item.line1, item.line2);
                    showing_clue = true;
                    found = true;
                    break;
                }
            }

            if(! found)
            {
                show_text("SEM RESPOSTA", "O silencio da casa parece", "estar esperando alguma coisa.");
                showing_clue = true;
            }
        }

        if(bn::keypad::start_pressed() && showing_clue)
        {
            text_sprites.clear();
            showing_clue = false;
        }

        bn::core::update();
    }
}
