//chip 8 projects 
//creates at 15:56 23/06/2026
//made by crazy_8


#include <SDL2/SDL_error.h>
#include <SDL2/SDL_video.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>
#include <SDL2/SDL.h>

#define ROM_START 0x200 
#define FONT_START 0x50
#define SCALE 10

uint8_t keypad[16] = {0};
uint8_t *memory;
uint8_t V[16];
int screen[32][64];
uint16_t PC = ROM_START;
uint16_t opcode;
uint16_t I;
uint16_t stack[16];
int SP = 0; 
uint8_t delay_timer = 0;
uint8_t sound_timer = 0;
int timer_cycles = 0;





int main(void) {

memory = calloc (4096, sizeof(uint8_t));

//errores de memory / memory error 
if (memory == NULL) {
    //
    perror("error alocating memory");
    free(memory);
    return EXIT_FAILURE;
}


//abrir file /open file
FILE *rom_file;
rom_file = fopen("pong.rom", "rb");
if (rom_file == NULL) {
    perror("rom file is null");
    free(memory);
    return EXIT_FAILURE;
}
//leer guardar / read save
uint8_t bytes[2];
uint16_t address = ROM_START;
int start = ROM_START;
while(fread(bytes, 1, 2, rom_file) == 2){
    if (start + 1 >= 4096){
    perror("error memory");
    free(memory);
    fclose(rom_file);
    return EXIT_FAILURE;
  
    }
memory [start] = bytes[0];
memory [start + 1] = bytes[1];
start = start + 2;


}

if(SDL_Init(SDL_INIT_VIDEO) != 0) {
    printf("%s", SDL_GetError());
    fclose(rom_file);
    free(memory);
    return EXIT_FAILURE;
}
//abrir window 
SDL_Window *window = SDL_CreateWindow(
    "CHIP-8 Pong",
    SDL_WINDOWPOS_CENTERED,
    SDL_WINDOWPOS_CENTERED,
    640,
    320,
    SDL_WINDOW_SHOWN
);
if (window == NULL){
        printf("window error: %s\n", SDL_GetError());
        SDL_Quit();
        fclose(rom_file);
        free(memory);
        return EXIT_FAILURE;
}   

            SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, 0);

if (renderer == NULL) {
    printf("renderer eror: %s\n", SDL_GetError());
    SDL_DestroyWindow(window);
    SDL_Quit();
    fclose(rom_file);
    free(memory);


    return EXIT_FAILURE;
}



int running = 1;

memset(screen, 0, sizeof(screen));

while (running && PC + 1 < start){
    SDL_Event event;

    while (SDL_PollEvent(&event)) {

        if (event.type == SDL_QUIT) {
            running = 0;
        }

        if (event.type == SDL_KEYDOWN || event.type == SDL_KEYUP) {

            uint8_t pressed = event.type == SDL_KEYDOWN;

            switch (event.key.keysym.sym) {

                case SDLK_w:
                    keypad[0x1] = pressed;
                    break;

                case SDLK_s:
                    keypad[0x4] = pressed;
                    break;

                case SDLK_UP:
                    keypad[0xC] = pressed;
                    break;

                case SDLK_DOWN:
                    keypad[0xD] = pressed;
                    break;

                case SDLK_ESCAPE:
                    running = 0;
                    break;
            }
        }
    }

    opcode = ((uint16_t)memory[PC] << 8) | memory[PC + 1];

    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
        running = 0;
        }
    }






    opcode = ((uint16_t)memory[PC] << 8) | memory[PC + 1];
    printf("opcode : 0x%04X\n", opcode);

    uint8_t first_digit = (opcode & 0xF000) >> 12;

    PC += 2;
    


switch (first_digit) {

    case 0x0: {
        if (opcode == 0x00EE) {
            if (SP == 0) {
                printf("Error: stack is empty\n");
                free(memory);
                fclose(rom_file);
                return EXIT_FAILURE;
            }

            SP--;
            PC = stack[SP];

            printf("Return to 0x%04X | SP=%d\n", PC, SP);
        }
        else if (opcode == 0x00E0) {
            memset(screen, 0, sizeof(screen));
            printf("Screen cleared\n");
        }
        else {
            printf("Unknown system opcode: 0x%04X\n", opcode);
        }

        break;
    }

    case 0x1: {
        uint16_t NNN = opcode & 0x0FFF;

        PC = NNN;

        printf("Jumped to 0x%04X\n", PC);
        break;
    }

    case 0x2: {
        uint16_t NNN = opcode & 0x0FFF;

        if (SP >= 16) {
            printf("Error: stack is full\n");
            free(memory);
            fclose(rom_file);
            return EXIT_FAILURE;
        }

        stack[SP] = PC;
        SP++;

        PC = NNN;

        printf(
            "cal to 0x%04X stored: 0x%04X  SP=%d\n",
            PC,
            stack[SP - 1],
            SP
        );

        break;
    }

    case 0x3: {
        uint8_t X = (opcode & 0x0F00) >> 8;
        uint8_t NN = opcode & 0x00FF;

        if (V[X] == NN) {
            PC += 2;

            printf(
                "v[%X] equals 0x%02X\n",
                X,
                NN
            );
        }

        break;
    }

    case 0x4: {
        uint8_t X = (opcode & 0x0F00) >> 8;
        uint8_t NN = opcode & 0x00FF;

        if (V[X] != NN) {
            PC += 2;

            printf(
                "V[%X] is not 0x%02X\n",
                X,
                NN
            );
        }

        break;
    }

    case 0x5: {
        uint8_t X = (opcode & 0x0F00) >> 8;
        uint8_t Y = (opcode & 0x00F0) >> 4;
        uint8_t last_digit = opcode & 0x000F;

        if (last_digit != 0) {
            printf(" 0x%04X\n", opcode);
            break;
        }

        if (V[X] == V[Y]) {
            PC += 2;

            
        }

        break;
    }

    case 0x6: {
        uint8_t X = (opcode & 0x0F00) >> 8;
        uint8_t NN = opcode & 0x00FF;

        V[X] = NN;

        printf("V[%X] = 0x%02X\n", X, V[X]);
        break;
    }

    case 0x7: {
        uint8_t X = (opcode & 0x0F00) >> 8;
        uint8_t NN = opcode & 0x00FF;

        V[X] = V[X] + NN;

        printf("V[%X] = 0x%02X\n", X, V[X]);
        break;
    }

    case 0x8: {
        uint8_t X = (opcode & 0x0F00) >> 8;
        uint8_t Y = (opcode & 0x00F0) >> 4;
        uint8_t instruction = opcode & 0x000F;

        uint8_t old_X = V[X];
        uint8_t old_Y = V[Y];

        switch (instruction) {

            case 0x0:
                V[X] = old_Y;
                printf("V[%X] = V[%X]\n", X, Y);
                break;

            case 0x1:
                V[X] = old_X | old_Y;
                printf("V[%X] = V[%X] OR V[%X]\n", X, X, Y);
                break;

            case 0x2:
                V[X] = old_X & old_Y;
                printf("V[%X] = V[%X] AND V[%X]\n", X, X, Y);
                break;

            case 0x3:
                V[X] = old_X ^ old_Y;
                printf("V[%X] = V[%X] XOR V[%X]\n", X, X, Y);
                break;

            case 0x4: {
                uint16_t result = (uint16_t)old_X + old_Y;

                V[X] = result & 0xFF;
                V[0xF] = result > 255;

                printf(
                    "V[%X] = 0x%02X | carry=%u\n",
                    X,
                    V[X],
                    V[0xF]
                );

                break;
            }

            case 0x5:
                V[X] = old_X - old_Y;
                V[0xF] = old_X >= old_Y;

                printf(
                    "V[%X] = 0x%02X | no borrow=%u\n",
                    X,
                    V[X],
                    V[0xF]
                );
                break;

            case 0x6:
                V[X] = old_X >> 1;
                V[0xF] = old_X & 0x01;

                printf(
                    "V[%X] shifted right | removed bit=%u\n",
                    X,
                    V[0xF]
                );
                break;

            case 0x7:
                V[X] = old_Y - old_X;
                V[0xF] = old_Y >= old_X;

                printf(
                    "V[%X] = V[%X] - V[%X]\n",
                    X,
                    Y,
                    X
                );
                break;

            case 0xE:
                V[X] = old_X << 1;
                V[0xF] = (old_X & 0x80) >> 7;

                printf(
                    "V[%X] shifted left  removed bit=%u\n",
                    X,
                    V[0xF]
                );
                break;

            default:
                printf("Unknown family : 0x%04X\n", opcode);
                break;
        }

        break;
    }

    case 0x9: {
        uint8_t X = (opcode & 0x0F00) >> 8;
        uint8_t Y = (opcode & 0x00F0) >> 4;
        uint8_t last_digit = opcode & 0x000F;

        if (last_digit != 0) {
            printf("Wron opcode: 0x%04X\n", opcode);
            break;
        }

        if (V[X] != V[Y]) {
            PC += 2;

            printf(
                "V[%X] is not V[%X]\n",
                X,
                Y
            );
        }

        break;
    }

    case 0xA: {
        uint16_t NNN = opcode & 0x0FFF;

        I = NNN;

        printf("I = 0x%04X\n", I);
        break;
    }

    case 0xB: {
        uint16_t NNN = opcode & 0x0FFF;

        PC = NNN + V[0];

        printf("saltado a 0x%04X using V0\n", PC);
        break;
    }

    case 0xC: {
        uint8_t X = (opcode & 0x0F00) >> 8;
        uint8_t NN = opcode & 0x00FF;
        uint8_t random_number = rand() & 0xFF;

        V[X] = random_number & NN;

        printf("V[%X] = random AND 0x%02X\n", X, NN);
        break;
    }

    case 0xD: {
        uint8_t X = (opcode & 0x0F00) >> 8;
        uint8_t Y = (opcode & 0x00F0) >> 4;
        uint8_t height = opcode & 0x000F;

        uint8_t position_X = V[X];
        uint8_t position_Y = V[Y];

        V[0xF] = 0;

        for (uint8_t row = 0; row < height; row++) {
            uint8_t sprite = memory[I + row];

            for (uint8_t bit = 0; bit < 8; bit++) {
                if ((sprite & (0x80 >> bit)) != 0) {
                    uint8_t pixel_X = (position_X + bit) % 64;
                    uint8_t pixel_Y = (position_Y + row) % 32;

                    if (screen[pixel_Y][pixel_X] == 1) {
                        V[0xF] = 1;
                    }

                    screen[pixel_Y][pixel_X] ^= 1;
                }
            }
        }

        printf(
            "Sprite drawn at X=%u Y=%u | collision=%u\n",
            position_X,
            position_Y,
            V[0xF]
        );

        break;
    }

    case 0xE: {
        uint8_t X = (opcode & 0x0F00) >> 8;
        uint8_t instruction = opcode & 0x00FF;
        uint8_t key = V[X] & 0x0F;

        if (instruction == 0x9E) {
            if (keypad[key] == 1) {
                PC += 2;
                printf("Key %X is pressed\n", key);
            }
        }
        else if (instruction == 0xA1) {
            if (keypad[key] == 0) {
                PC += 2;
                printf("Key %X is not pressed\n", key);
            }
        }
        else {
            printf("Unknown keyboard opcode: 0x%04X\n", opcode);
        }

        break;
    }

    case 0xF: {
        uint8_t X = (opcode & 0x0F00) >> 8;
        uint8_t instruction = opcode & 0x00FF;

        switch (instruction) {

            case 0x07:
                V[X] = delay_timer;

                printf(
                    "V[%X] = delay timer: %u\n",
                    X,
                    delay_timer
                );
                break;

            case 0x0A: {
                //
                int pressed_key = -1;

                for (int key = 0; key < 16; key++) {
                    if (keypad[key] == 1) {
                        pressed_key = key;
                        break;
                    }
                }

                if (pressed_key == -1) {
                    PC -= 2;
                    printf("Waiting for a key\n");
                }
                else {
                    V[X] = pressed_key;
                    printf("Key %X stored in V[%X]\n", pressed_key, X);
                }

                break;
            }

            case 0x15:
                delay_timer = V[X];

                printf("Delay timer = %u\n", delay_timer);
                break;

            case 0x18:
                sound_timer = V[X];

                printf("Sound timer = %u\n", sound_timer);
                break;

            case 0x1E:
                I = I + V[X];

                printf("I = 0x%04X\n", I);
                break;

            case 0x29:
                I = FONT_START + ((V[X] & 0x0F) * 5);

                printf("I points to font at 0x%04X\n", I);
                break;

            case 0x33:
                memory[I] = V[X] / 100;
                memory[I + 1] = (V[X] / 10) % 10;
                memory[I + 2] = V[X] % 10;

                printf("bcd stored at 0x%04X\n", I);
                break;

            case 0x55:
                for (uint8_t register_number = 0;
                     register_number <= X;
                     register_number++) {

                    memory[I + register_number] = V[register_number];
                }

                printf("Registers stored in memory\n");
                break;

            case 0x65:
                for (uint8_t register_number = 0;
                     register_number <= X;
                     register_number++) {

                    V[register_number] = memory[I + register_number];
                }

                printf("Registers loaded from memory\n");
                break;

            default:
                printf("Unimplemented F opcode: 0x%04X\n", opcode);
                break;
            }

         break;
        } 

    default:
        printf("Unknown opcode family: 0x%X\n", first_digit);
        break;

    }
timer_cycles++;

if (timer_cycles >= 16) {
    if (delay_timer > 0) {
        delay_timer--;
        printf("Delay timer: %u\n", delay_timer);
    }

    if (sound_timer > 0) {
        sound_timer--;
    }

    timer_cycles = 0;
}

SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
SDL_RenderClear(renderer);

SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

for (int y = 0; y < 32; y++) {
    for (int x = 0; x < 64; x++) {

        if (screen[y][x] == 1) {
            SDL_Rect pixel;

            pixel.x = x * 10;
            pixel.y = y * 10;
            pixel.w = 10;
            pixel.h = 10;

            SDL_RenderFillRect(renderer, &pixel);
        }
    }
}

SDL_RenderPresent(renderer);
SDL_Delay(2);


}  // closes while

fclose(rom_file);
free(memory);

return 0;

}  // closes main