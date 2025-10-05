#include "simon.h"

const int tecla[LADO_MATRIZ][LADO_MATRIZ] = {
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1},
    {0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1},
    {0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1},
    {0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1},
    {0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
};

const SDL_Color colores[8] = {
    {255,   0,   0, 255}, // 0: Rojo
    {  0, 255, 255, 255}, // Cian
    {255, 255,   0, 255}, // Amarillo
    {  0, 255,   0, 255}, // Verde
    {255,   0, 255, 255}, // Rosa
    {128,   0, 128, 255},  // Púrpura
    {  0,   0, 255, 255}, // Azul
    {255, 128,   0, 255} // Naranja
};

bool sdl_inicializar(Juego* juego) {
    if(SDL_Init(SDL_INIT_EVERYTHING) < 0) {
        fprintf(stderr, "error al inicializar SDL2: %s\n", SDL_GetError());
        return false;
    }

    if(TTF_Init() < 0) {
        fprintf(stderr, "error al inicializar SDL_ttf: %s\n", TTF_GetError());
        return false;
    }

    int mix_init = Mix_Init(MIX_INIT_MP3);
    if(mix_init == 0) {
        fprintf(stderr, "error al inicializar SDL_mixer: %s\n", Mix_GetError());
        return false;
    }
    if (Mix_OpenAudio(MIX_DEFAULT_FREQUENCY, MIX_DEFAULT_FORMAT, MIX_DEFAULT_CHANNELS, 1024) < 0) {
        fprintf(stderr, "error al abrir dispositivo de audio: %s\n", Mix_GetError());
        return false;
    }

    Mix_VolumeMusic(VOLUMEN);
    Mix_Volume(-1, VOLUMEN);

    juego->ventana = SDL_CreateWindow(NOMBRE_VENTANA, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, ANCHO_VENTANA, ALTO_VENTANA, 0);
    if(juego->ventana == NULL) {
        fprintf(stderr, "error al crear ventana: %s\n", SDL_GetError());
        return false;
    }

    juego->renderer = SDL_CreateRenderer(juego->ventana, -1, 0);
    if(juego->renderer == NULL) {
        fprintf(stderr, "error al crear el renderer: %s\n", SDL_GetError());
        return false;
    }

    SDL_Surface *icono = SDL_LoadBMP("d-saturn.bmp");
    if (!icono) {
        fprintf(stderr, "error al cargar icono: %s\n", SDL_GetError());
        return false;
    }

    SDL_SetWindowIcon(juego->ventana, icono);
    SDL_FreeSurface(icono);

    return true;
}

bool cargar_medios(Juego* juego) {
    SDL_Surface* sup_fondo = SDL_LoadBMP("diez.bmp");
    if(!sup_fondo) {
        fprintf(stderr, "error al cargar fondo.bmp: %s\n", SDL_GetError());
        return false;
    }
    juego->fondo = SDL_CreateTextureFromSurface(juego->renderer, sup_fondo);
    if(!juego->fondo) {
        fprintf(stderr, "error al crear textura para fondo: %s\n", SDL_GetError());
        return false;
    }
    SDL_FreeSurface(sup_fondo);

    juego->titulo.fuente = TTF_OpenFont("fnt/GallaeciaForte.ttf", TAM_TITULO);
    if(juego->titulo.fuente == NULL) {
        fprintf(stderr, "error al cargar fuente para titulos: %s\n", TTF_GetError());
        return false;
    }

    juego->normal.fuente = TTF_OpenFont("fnt/ModernDOS.ttf", TAM_NORMAL);
    if(juego->titulo.fuente == NULL) {
        fprintf(stderr, "error al cargar fuente para texto normal: %s\n", TTF_GetError());
        return false;
    }

    juego->chico.fuente = TTF_OpenFont("fnt/ModernDOS.ttf", TAM_CHICO);
    if(juego->titulo.fuente == NULL) {
        fprintf(stderr, "error al cargar fuente para texto chico: %s\n", TTF_GetError());
        return false;
    }

    juego->boton.fuente = TTF_OpenFont("fnt/pepgenius.ttf", TAM_CHICO);
    if(juego->boton.fuente == NULL) {
        fprintf(stderr, "error al cargar fuente para botones: %s\n", TTF_GetError());
        return false;
    }

    juego->musica = Mix_LoadMUS("snd/musica.mp3");
    if(juego->musica == NULL) {
        fprintf(stderr, "error al cargar musica.mp3: %s\n", Mix_GetError());
        return false;
    }

    juego->a_sonido = Mix_LoadWAV("snd/dbz.mp3");
    if(juego->a_sonido == NULL) {
        fprintf(stderr, "error al cargar dbz.mp3: %s\n", Mix_GetError());
        return false;
    }

    return true;
}

void loop_principal(Juego* juego) {
    bool corriendo = true;
    EstadoJuego estado = MENU;
    char jugador[100] = "ingresa tu nombre...";
    char teclas[100] = "entre 3 y 8 teclas";
    char duracion[100] = "máximo 2000ms";
    char timbre[100] = "notas musicales, violín, gato, rana";
    //SDL_Texture* tecla;
    SDL_Rect botonMusica = {970, 670, 10 ,10};

    while(corriendo) {
        SDL_Event evento;
            while(SDL_PollEvent(&evento)) {
                switch(evento.type) {
                    case SDL_QUIT:
                        corriendo = false;
                        break;
                    case SDL_KEYDOWN:
                    switch(evento.key.keysym.scancode) {
                        case SDL_SCANCODE_ESCAPE:
                            corriendo = false;
                            break;

                        case SDL_SCANCODE_M:
                            if(Mix_PausedMusic())
                                Mix_ResumeMusic();
                            else
                                Mix_PauseMusic();
                            break;

                        default:
                            break;
                        }
                    case SDL_MOUSEBUTTONDOWN:
                        SDL_MouseButtonEvent* mouse = &evento.button;
                        if(mouse->button == SDL_BUTTON_LEFT) {
                            //Mix_PlayChannel(-1, juego->a_sonido, 0);
                            int mouseX = evento.button.x;
                            int mouseY = evento.button.y;
                            if(SDL_PointInRect(&(SDL_Point){mouseX, mouseY}, &botonMusica)) {
                                if(Mix_PausedMusic())
                                    Mix_ResumeMusic();
                                else
                                    Mix_PauseMusic();
                            }
                        }
                        break;
                default:
                    break;
                }

                switch(estado) {
                    case MENU:
                        manejoMenu(&evento, &estado, jugador);
                        break;
                    case STATS:
                        manejoEstadisticas(&evento, &estado);
                        break;
                    case CONFIG:
                        manejoConfiguracion(&evento, &estado, jugador, teclas, duracion, timbre);
                        break;
                    //case JUEGO:
                        //manejoJuego(&evento, &estado, matriz, tecla);
                        //break;
                    case CREDITOS:
                        manejoCreditos(&evento, &estado);
                        break;
                    default:
                        break;
                }
            }

        SDL_RenderClear(juego->renderer);
        SDL_RenderCopy(juego->renderer, juego->fondo, NULL, NULL);
        renderizarTxt(juego->renderer, &juego->boton, "M", &botonMusica, COLOR_TEXTO);

        switch(estado) {
            case MENU:
                renderizarMenu(juego->renderer, &juego->titulo, &juego->normal, jugador);
                break;
            case CREDITOS:
                renderizarCreditos(juego->renderer, &juego->titulo, &juego->boton, &juego->chico);
                break;
            case STATS:
                renderizarEstadisticas(juego->renderer, &juego->titulo, &juego->boton, &juego->chico);
                break;
            case CONFIG:
                renderizarConfiguracion(juego->renderer, &juego->titulo, &juego->boton, &juego->normal, teclas, duracion, timbre);
                break;
            case JUEGO:
                //int numTeclas = atoi(teclas);
                renderizarJuego(juego->renderer, &juego->boton/*&juego->chico, const int* numteclas*/);
                break;
            default:
                break;
        }

        SDL_RenderPresent(juego->renderer);
        SDL_Delay(16);
    }

    finalizar(juego);
}

void manejoMenu(SDL_Event* evento, EstadoJuego* estado, char* jugador) {
    int x_boton = (ANCHO_VENTANA - (ANCHO_BOTON * 3 + PADDING_HORIZONTAL * 2)) / 2;
    int x_campo = (ANCHO_VENTANA - ANCHO_CAMPO) / 2;
    int y_campo = ALTO_VENTANA - (ALTO_BOTON * 3) - PADDING_VERTICAL;
    int y_boton = ALTO_VENTANA - ALTO_BOTON - PADDING_VERTICAL;

    SDL_Rect campoNombre = {x_campo, y_campo, ANCHO_CAMPO, ALTO_BOTON};
    SDL_Rect botonStats = {x_boton, y_boton, ANCHO_BOTON, ALTO_BOTON};
    SDL_Rect botonConfig = {x_boton + ANCHO_BOTON + PADDING_HORIZONTAL, y_boton, ANCHO_BOTON, ALTO_BOTON};
    SDL_Rect botonCreds = {x_boton + (ANCHO_BOTON + PADDING_HORIZONTAL) * 2, y_boton, ANCHO_BOTON, ALTO_BOTON};
    static SDL_bool escribiendo = SDL_FALSE;

    if(evento->type == SDL_MOUSEBUTTONDOWN) {
        int mouseX = evento->button.x;
        int mouseY = evento->button.y;

        if(SDL_PointInRect(&(SDL_Point){mouseX, mouseY}, &botonConfig)) {
            printf("boton jugar presionado!\n");
            *estado = CONFIG;
        }

        else if(SDL_PointInRect(&(SDL_Point){mouseX, mouseY}, &botonStats)) {
            printf("boton estadisticas presionado!\n");
            *estado = STATS;
        }

        else if(SDL_PointInRect(&(SDL_Point){mouseX, mouseY}, &botonCreds)) {
            printf("boton creditos presionado!\n");
            *estado = CREDITOS;
        }

        else if (SDL_PointInRect(&(SDL_Point){mouseX, mouseY}, &campoNombre)) {
            SDL_StartTextInput();
            escribiendo = SDL_TRUE;
            if(strcmp(jugador, "ingresa tu nombre...") == 0)
                jugador[0] = '\0';
            }
            else {
                escribiendo = SDL_FALSE;
                SDL_StopTextInput();
            }
        }

    if(evento->type == SDL_KEYDOWN) {
        if(escribiendo) {
            switch(evento->key.keysym.sym) {
            case SDLK_BACKSPACE:
                if(strlen(jugador) > 0)
                    jugador[strlen(jugador) - 1] = '\0';
                break;
            case SDLK_RETURN:
                escribiendo = SDL_FALSE;
                SDL_StopTextInput();
                break;
            default:
                break;
            }
        }
    }

    if(evento->type == SDL_TEXTINPUT) {
        if(escribiendo)
            if(strlen(jugador) + strlen(evento->text.text) < 99)
                strcat(jugador, evento->text.text);
    }
}

void renderizarMenu(SDL_Renderer* renderer, Texto* titulo, Texto* botones, char* jugador) {
    SDL_Rect campoTitulo;
    renderizarTitulo(renderer, titulo, "Universe Simon!", &campoTitulo);

    int x_boton = (ANCHO_VENTANA - (ANCHO_BOTON * 3 + PADDING_HORIZONTAL * 2)) / 2;
    int x_campo = (ANCHO_VENTANA - ANCHO_CAMPO) / 2;
    int y_campo = ALTO_VENTANA - (ALTO_BOTON * 3) - PADDING_VERTICAL;
    int y_boton = ALTO_VENTANA - ALTO_BOTON - PADDING_VERTICAL;

    SDL_Rect campoNombre = {x_campo, y_campo, ANCHO_CAMPO, ALTO_BOTON};
    SDL_Rect botonStats = {x_boton, y_boton, ANCHO_BOTON, ALTO_BOTON};
    SDL_Rect botonConfig = {x_boton + ANCHO_BOTON + PADDING_HORIZONTAL, y_boton, ANCHO_BOTON, ALTO_BOTON};
    SDL_Rect botonCreds = {x_boton + (ANCHO_BOTON + PADDING_HORIZONTAL) * 2, y_boton, ANCHO_BOTON, ALTO_BOTON};

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer, &campoNombre);

    //SDL_SetRenderDrawColor(renderer, 63, 170, 232, 255);
    SDL_SetRenderDrawColor(renderer, 36, 19, 30, 1); //diez
    //SDL_SetRenderDrawColor(renderer, 35, 55, 96, 1); tres
    //SDL_SetRenderDrawColor(renderer, 18, 16, 34, 1); dos
    //SDL_SetRenderDrawColor(renderer, 51, 57, 94, 1); cuatro v1
    //SDL_SetRenderDrawColor(renderer, 6, 9, 22, 1); //cuatro v2 !!
    //SDL_SetRenderDrawColor(renderer, 48, 17, 31, 1); seis
    //SDL_SetRenderDrawColor(renderer, 71, 34, 77, 1); siete
    //SDL_SetRenderDrawColor(renderer, 62, 25, 50, 1); //diez
    SDL_RenderFillRect(renderer, &botonStats);
    SDL_RenderFillRect(renderer, &botonConfig);
    SDL_RenderFillRect(renderer, &botonCreds);

    renderizarTxt(renderer, botones, "ESTADISTICAS", &botonStats, COLOR_TEXTO);
    renderizarTxt(renderer, botones, "JUGAR", &botonConfig, COLOR_TEXTO);
    renderizarTxt(renderer, botones, "CREDITOS", &botonCreds, COLOR_TEXTO);
    renderizarTxt(renderer, botones, jugador, &campoNombre, COLOR_TEXTO);
}

void  manejoEstadisticas(SDL_Event* evento, EstadoJuego* estado) {
    SDL_Rect botonAtras = {20, 20, 10, 10};

    if(evento->type == SDL_MOUSEBUTTONDOWN) {
        int mouseX = evento->button.x;
        int mouseY = evento->button.y;

        if(SDL_PointInRect(&(SDL_Point){mouseX, mouseY}, &botonAtras)) {
            printf("boton atras presionado!\n");
            *estado = MENU;
        }
    }
}

void renderizarEstadisticas(SDL_Renderer* renderer, Texto* titulo, Texto* boton, Texto* info_texto) {
    SDL_Rect statsTitulo;
    SDL_Rect botonAtras = {20, 20, 10, 10};

    renderizarTitulo(renderer, titulo, "ESTADISTICAS", &statsTitulo);
    renderizarAtras(renderer, boton, &botonAtras);

    //falta impresion de archivo estadisticas
}

void manejoCreditos(SDL_Event *evento, EstadoJuego* estado) {
    SDL_Rect botonAtras = {20, 20, 10, 10};

    if(evento->type == SDL_MOUSEBUTTONDOWN) {
        int mouseX = evento->button.x;
        int mouseY = evento->button.y;

        if(SDL_PointInRect(&(SDL_Point){mouseX, mouseY}, &botonAtras)) {
            printf("boton atras presionado!\n");
            *estado = MENU;
        }
    }
}

void renderizarCreditos(SDL_Renderer* renderer, Texto* titulo, Texto* boton, Texto* chico) {
    SDL_Rect credsTitulo;
    SDL_Rect grupo = {500, 200, 0, 0};
    SDL_Rect nombreMLF = {500, 300, 0, 0};
    SDL_Rect nombreTMR = {500, 350, 0, 0};
    SDL_Rect nombreMA = {500, 400, 0, 0};
    SDL_Rect copyright = {500, 600, 0, 0};
    SDL_Rect botonAtras = {20, 20, 10, 10};

    renderizarTitulo(renderer, titulo, "CREDITOS", &credsTitulo);
    renderizarAtras(renderer, boton, &botonAtras);
    renderizarTxt(renderer, chico, "GRUPO SATURNO:", &grupo, COLOR_TITULO);
    renderizarTxt(renderer, chico, "Maria Luz Fraschetto", &nombreMLF, COLOR_TITULO);
    renderizarTxt(renderer, chico, "Thomas Marin Rombola", &nombreTMR, COLOR_TITULO);
    renderizarTxt(renderer, chico, "Matias Antunez", &nombreMA, COLOR_TITULO);
    renderizarTxt(renderer, chico, "copyright © Grupo Saturno, Septiembre - Octubre 2025.", &copyright, COLOR_TEXTO);
}

void manejoConfiguracion(SDL_Event* evento, EstadoJuego* estado, const char* jugador, char* teclas, char* duracion, char* timbre) {
    SDL_Rect botonAtras = {20, 20, 10, 10};

    SDL_Rect txtTeclas = {PADDING_HORIZONTAL * 2, 200, ANCHO_BOTON, ALTO_BOTON};
    SDL_Rect txtDuracion = {PADDING_HORIZONTAL * 2, txtTeclas.y + PADDING_VERTICAL, ANCHO_BOTON, ALTO_BOTON};
    SDL_Rect txtTimbre = {PADDING_HORIZONTAL * 2, txtTeclas.y + (PADDING_VERTICAL * 2), ANCHO_BOTON, ALTO_BOTON};
    SDL_Rect txtModo = {PADDING_HORIZONTAL * 2, txtTeclas.y + (PADDING_VERTICAL * 3), ANCHO_BOTON, ALTO_BOTON};
    SDL_Rect botonJugar = {(ANCHO_VENTANA - (ANCHO_BOTON / 1.5)) / 2, ALTO_VENTANA - ALTO_BOTON - PADDING_VERTICAL, ANCHO_BOTON / 1.5, ALTO_BOTON};

    static CampoActivo campo = NINGUNO;
    SDL_Rect campoTeclas = {PADDING_HORIZONTAL * 3 + txtTeclas.w, txtTeclas.y, ANCHO_CAMPO * 1.35, ALTO_BOTON};
    SDL_Rect campoDuracion = {PADDING_HORIZONTAL * 3 + txtDuracion.w, txtTeclas.y + PADDING_VERTICAL, ANCHO_CAMPO * 1.35, ALTO_BOTON};
    SDL_Rect campoTimbre = {PADDING_HORIZONTAL * 3 + txtTimbre.w, txtTeclas.y + (PADDING_VERTICAL * 2), ANCHO_CAMPO * 1.35, ALTO_BOTON};

    SDL_Rect botonMozart = {campoTimbre.x, campoTimbre.y + PADDING_VERTICAL, ANCHO_BOTON * 0.98, ALTO_BOTON};
    SDL_Rect botonSchonberg = {botonMozart.x + botonMozart.w + PADDING_HORIZONTAL, botonMozart.y, ANCHO_BOTON * 0.98, ALTO_BOTON};
    SDL_Rect botonUniverse = {campoTimbre.x, botonMozart.y + PADDING_VERTICAL, ANCHO_BOTON * 0.98, ALTO_BOTON};
    SDL_Rect botonDesafio = {botonUniverse.x + botonUniverse.w + PADDING_HORIZONTAL, botonUniverse.y, ANCHO_BOTON * 0.98, ALTO_BOTON};

    if(evento->type == SDL_MOUSEBUTTONDOWN) {
        int mouseX = evento->button.x;
        int mouseY = evento->button.y;

        if(SDL_PointInRect(&(SDL_Point){mouseX, mouseY}, &botonAtras)) {
            printf("boton atras presionado!\n");
            *estado = MENU;
        }

        else if(SDL_PointInRect(&(SDL_Point){mouseX, mouseY}, &botonJugar))  {
            printf("juego iniciado!\n");
            *estado = JUEGO;
        }

        else if(SDL_PointInRect(&(SDL_Point){mouseX, mouseY}, &campoTeclas)) {
            campo = TECLAS;
            SDL_StartTextInput();
            if(strcmp(teclas, "entre 3 y 8 teclas") == 0)
                teclas[0] = '\0';
        }

        else if(SDL_PointInRect(&(SDL_Point){mouseX, mouseY}, &campoDuracion)) {
            campo = DURACION;
            SDL_StartTextInput();
            if(strcmp(duracion, "máximo 2000ms") == 0)
                duracion[0] = '\0';
        }

        else if(SDL_PointInRect(&(SDL_Point){mouseX, mouseY}, &campoTimbre)) {
            campo = TIMBRE;
            SDL_StartTextInput();
            if(strcmp(timbre, "notas musicales, violín, gato, rana") == 0)
                timbre[0] = '\0';
        }
        else {
            campo = NINGUNO;
            SDL_StopTextInput();
        }

        /*if(campo != NINGUNO) {
            char* txtValidar = NULL;
            if(campo == TECLAS)
                txtValidar = teclas;
            else if(campo == DURACION)
                txtValidar = duracion;
            else if(campo == TIMBRE)
                txtValidar = timbre;
            if(validarCampo(campo, txtValidar)) {
                campo = NINGUNO;
                SDL_StopTextInput();
            }
        }*/

    }

    if(evento->type == SDL_KEYDOWN) {
        if(campo != NINGUNO) {
            char* txtCampo = NULL;
            if(campo == TECLAS)
                txtCampo = teclas;
            else if(campo == DURACION)
                txtCampo = duracion;
            else if(campo == TIMBRE)
                txtCampo = timbre;
            switch(evento->key.keysym.sym) {
            case SDLK_BACKSPACE:
                if(strlen(txtCampo) > 0)
                    txtCampo[strlen(txtCampo) - 1] = '\0';
                break;
            case SDLK_RETURN:
                if(validarCampo(campo, txtCampo)) {
                    campo = NINGUNO;
                    SDL_StopTextInput();
                }
                break;
            default:
                break;
            }
            //printf("txtcampo: %s\n", txtCampo);
        }
    }

    if(evento->type == SDL_TEXTINPUT) {
        if(campo != NINGUNO) {
            char* txtCampo = NULL;
            if(campo == TECLAS)
                txtCampo = teclas;
            else if(campo == DURACION)
                txtCampo = duracion;
            else if(campo == TIMBRE)
                txtCampo = timbre;

            if(strlen(txtCampo) + strlen(evento->text.text) < 99) {
                strcat(txtCampo, evento->text.text);
                //printf("txtcampo: %s\n", txtCampo);
            }
        }
    }
}

bool validarCampo(CampoActivo campo, const char* texto) {
    if (campo == TECLAS) {
        int valor = atoi(texto);
        for (int i = 0; texto[i] != '\0'; i++) {
            if (texto[i] < '0' || texto[i] > '9') {
                printf("ERROR: El campo Teclas solo debe contener numeros.\n");
                return false;
            }
        }

        if (valor < 3 || valor > 8) {
            printf("ERROR: Ingrese un valor entre 3 y 8 teclas.\n");
            return false;
        }

    } else if (campo == DURACION) {
        int valor = atoi(texto);
        for (int i = 0; texto[i] != '\0'; i++) {
            if (texto[i] < '0' || texto[i] > '9') {
                printf("ERROR: El campo Duracion solo debe contener numeros positivos.\n");
                return false;
            }
        }

        if (valor > 2000 || valor < 1) {
            printf("ERROR: La duracion debe ser un numero mayor que cero y menor o igual que 2000ms.\n");
            return false;
        }

    } else if (campo == TIMBRE) {
        const char* opciones[] = {"notas musicales", "violin", "gato", "rana"};
        bool esValido = false;

        for (int i = 0; i < 4; i++) {
            if (strcasecmp(texto, opciones[i]) == 0) {
                esValido = true;
                break;
            }
        }

        if (!esValido) {
            printf("ERROR: Timbre no valido. Use: 'notas musicales', 'violin', 'gato' o 'rana'.\n");
            return false;
        }
    }

    return true;
}

void renderizarConfiguracion(SDL_Renderer* renderer, Texto* titulo, Texto* boton, Texto* normal, char* teclas, char* duracion, char* timbre) {
    SDL_Rect configTitulo;
    SDL_Rect botonAtras = {20, 20, 10, 10};

    SDL_Rect txtTeclas = {PADDING_HORIZONTAL * 2, 200, ANCHO_BOTON, ALTO_BOTON};
    SDL_Rect txtDuracion = {PADDING_HORIZONTAL * 2, txtTeclas.y + PADDING_VERTICAL, ANCHO_BOTON, ALTO_BOTON};
    SDL_Rect txtTimbre = {PADDING_HORIZONTAL * 2, txtTeclas.y + (PADDING_VERTICAL * 2), ANCHO_BOTON, ALTO_BOTON};
    SDL_Rect txtModo = {PADDING_HORIZONTAL * 2, txtTeclas.y + (PADDING_VERTICAL * 3), ANCHO_BOTON, ALTO_BOTON};
    SDL_Rect botonJugar = {(ANCHO_VENTANA - (ANCHO_BOTON / 1.5)) / 2, ALTO_VENTANA - ALTO_BOTON - PADDING_VERTICAL, ANCHO_BOTON / 1.5, ALTO_BOTON};

    SDL_Rect campoTeclas = {PADDING_HORIZONTAL * 3 + txtTeclas.w, txtTeclas.y, ANCHO_CAMPO * 1.35, ALTO_BOTON};
    SDL_Rect campoDuracion = {PADDING_HORIZONTAL * 3 + txtDuracion.w, txtTeclas.y + PADDING_VERTICAL, ANCHO_CAMPO * 1.35, ALTO_BOTON};
    SDL_Rect campoTimbre = {PADDING_HORIZONTAL * 3 + txtTimbre.w, txtTeclas.y + (PADDING_VERTICAL * 2), ANCHO_CAMPO * 1.35, ALTO_BOTON};

    SDL_Rect botonMozart = {campoTimbre.x, campoTimbre.y + PADDING_VERTICAL, ANCHO_BOTON * 0.98, ALTO_BOTON};
    SDL_Rect botonSchonberg = {botonMozart.x + botonMozart.w + PADDING_HORIZONTAL, botonMozart.y, ANCHO_BOTON * 0.98, ALTO_BOTON};
    SDL_Rect botonUniverse = {campoTimbre.x, botonMozart.y + PADDING_VERTICAL, ANCHO_BOTON * 0.98, ALTO_BOTON};
    SDL_Rect botonDesafio = {botonUniverse.x + botonUniverse.w + PADDING_HORIZONTAL, botonUniverse.y, ANCHO_BOTON * 0.98, ALTO_BOTON};

    SDL_SetRenderDrawColor(renderer, 36, 19, 30, 1);
    SDL_RenderFillRect(renderer, &botonJugar);
    SDL_RenderFillRect(renderer, &botonMozart);
    SDL_RenderFillRect(renderer, &botonSchonberg);
    SDL_RenderFillRect(renderer, &botonUniverse);
    SDL_RenderFillRect(renderer, &botonDesafio);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer, &campoTeclas);
    SDL_RenderFillRect(renderer, &campoDuracion);
    SDL_RenderFillRect(renderer, &campoTimbre);

    renderizarTitulo(renderer, titulo, "CONFIGURACION", &configTitulo);
    renderizarAtras(renderer, boton, &botonAtras);
    renderizarTxt(renderer, normal, "Número de teclas:", &txtTeclas, COLOR_TITULO);
    renderizarTxt(renderer, normal, teclas, &campoTeclas, COLOR_TEXTO);
    renderizarTxt(renderer, normal, "Duración inicial:", &txtDuracion, COLOR_TITULO);
    renderizarTxt(renderer, normal, duracion, &campoDuracion, COLOR_TEXTO);
    renderizarTxt(renderer, normal, "Timbre de sonido:", &txtTimbre, COLOR_TITULO);
    renderizarTxt(renderer, normal, timbre, &campoTimbre, COLOR_TEXTO);
    renderizarTxt(renderer, normal, "Modo de juego:", &txtModo, COLOR_TITULO);
    renderizarTxt(renderer, normal, "MOZART", &botonMozart, COLOR_TEXTO);
    renderizarTxt(renderer, normal, "SCHÖNBERG", &botonSchonberg, COLOR_TEXTO);
    renderizarTxt(renderer, normal, "UNIVERSE", &botonUniverse, COLOR_TEXTO);
    renderizarTxt(renderer, normal, "DESAFÍO", &botonDesafio, COLOR_TEXTO);
    renderizarTxt(renderer, normal, "¡JUGAR!", &botonJugar, COLOR_TEXTO);
}

void renderizarJuego(SDL_Renderer* renderer, Texto* boton/*Texto* chico, const int* numTeclas*/) {
    SDL_Rect botonAtras = {20, 20, 10, 10};
    renderizarAtras(renderer, boton, &botonAtras);

    int ladoTablero = LADO_MATRIZ * TAM_PIXEL;
    int centroX = (ANCHO_VENTANA - ladoTablero) / 2;
    int centroY = (ALTO_VENTANA - ladoTablero) / 2;

    for(int y = 0; y < LADO_MATRIZ; y++) {
        for(int x = 0; x < LADO_MATRIZ; x++) {
            int puntoX = centroX + x * TAM_PIXEL;
            int puntoY = centroY + y * TAM_PIXEL;

            SDL_Rect rect = {puntoX, puntoY, TAM_PIXEL, TAM_PIXEL};

            int valor = ochoTeclas[y][x];

            switch (valor) {
                case 19: // Negro
                    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
                    break;
                case 20:
                    continue;
                case 11: // Rojo
                    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
                    break;
                case 12: // Cian
                    SDL_SetRenderDrawColor(renderer, 0, 255, 255, 255);
                    break;
                case 13: // Amarillo
                    SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);
                    break;
                case 14: // Verde
                    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
                    break;
                case 15: // Magenta
                    SDL_SetRenderDrawColor(renderer, 255, 0, 255, 255);
                    break;
                case 16: // Violeta
                    SDL_SetRenderDrawColor(renderer, 128, 0, 128, 255);
                    break;
                case 17: // Azul
                    SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
                    break;
                case 18: // Naranja
                    SDL_SetRenderDrawColor(renderer, 255, 128, 0, 255);
                    break;
                default:
                    SDL_SetRenderDrawColor(renderer, 255, 0, 255, 255);
                    break;
            }

            SDL_RenderFillRect(renderer, &rect);
        }
    }


    /*int lado = RADIO_TECLA;
    SDL_Surface* superficie = SDL_CreateRGBSurfaceWithFormat(0, lado, lado, 32, SDL_PIXELFORMAT_RGBA32);
    if(!superficie) {
        fprintf(stderr, "error al crear superficie para el tablero: %s\n", SDL_GetError());
        return false;
    }

    Uint32 blanco = SDL_MapRGBA(superficie->format, 255, 255, 255, 255);
    SDL_FillRect(superficie, NULL, SDL_MapRGBA(superficie->format, 0, 0, 0, 0));

    for(int y=0; y < LADO_MATRIZ; y++) {
        for(int x=0; x < LADO_MATRIZ; x++) {
            if(tecla[y][x] == 1) {
                SDL_Rect rect = {x*TAM_PIXEL, y*TAM_PIXEL, TAM_PIXEL, TAM_PIXEL};
                SDL_FillRect(superficie, &rect, blanco);
            }
        }
    }

    SDL_Texture* textura = SDL_CreateTextureFromSurface(renderer, superficie);
    SDL_SetTextureBlendMode(textura, SDL_BLENDMODE_BLEND);
    SDL_FreeSurface(superficie);

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);

    // Dibuja líneas horizontales para rellenar el círculo
    for (int y = -RADIO_TECLA; y <= RADIO_TECLA; y++) {
        int x_limit = (int)sqrt((double)RADIO_TECLA * RADIO_TECLA - y * y);
        SDL_RenderDrawLine(renderer, ANCHO_VENTANA / 2 - x_limit, ALTO_VENTANA / 2 + y, ANCHO_VENTANA / 2 + x_limit, ALTO_VENTANA / 2 + y);
    }

    double anguloTecla = 360.0 / 8; //numTeclas
    double anguloInicial = 270.0 + (anguloTecla / 2.0);
    SDL_Rect destRect = {(ANCHO_VENTANA / 2) - RADIO_TECLA, (ALTO_VENTANA / 2) - RADIO_TECLA, RADIO_TECLA - 3, RADIO_TECLA - 3};
    SDL_Point pivote = {RADIO_TECLA, RADIO_TECLA};

    for(int i = 0; i < 8; i++) {
        SDL_Color color = colores[i];
        double anguloRotacion = i * anguloTecla + anguloInicial;

        SDL_SetTextureColorMod(textura, color.r, color.g, color.b);
        SDL_SetTextureAlphaMod(textura, color.a);
        SDL_RenderCopyEx(renderer, textura, NULL, &destRect, anguloRotacion, &pivote, SDL_FLIP_NONE);
    }

    // Color Negro para los bordes
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);

    const double ANGULO_INICIAL_AJUSTADO = 345;
    const int RADIO_BORDE = RADIO_TECLA;

    // --- Borde Circular Exterior ---
    const int RADIO_EXTERIOR = RADIO_TECLA + 20;
    const int GROSOR_BORDE = 30;

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);

    // Iterar sobre un cuadrante y reflejar (más rápido que iterar 360 grados)
    for (int x = -RADIO_EXTERIOR; x <= 0; x++) {
        int y = (int)sqrt(RADIO_EXTERIOR * RADIO_EXTERIOR - x * x);

    // Dibuja los 8 puntos (círculo simétrico)
    for (int g = 0; g < GROSOR_BORDE; g++) {
        SDL_RenderDrawPoint(renderer, ANCHO_VENTANA / 2 + x, ALTO_VENTANA / 2 + y - g);
        SDL_RenderDrawPoint(renderer, ANCHO_VENTANA / 2 - x, ALTO_VENTANA / 2 + y - g);
        SDL_RenderDrawPoint(renderer, ANCHO_VENTANA / 2 + x, ALTO_VENTANA / 2 - y + g);
        SDL_RenderDrawPoint(renderer, ANCHO_VENTANA / 2 - x, ALTO_VENTANA / 2 - y + g);
        SDL_RenderDrawPoint(renderer, ANCHO_VENTANA / 2 + y - g, ALTO_VENTANA / 2 + x);
        SDL_RenderDrawPoint(renderer, ANCHO_VENTANA / 2 - y + g, ALTO_VENTANA / 2 + x);
        SDL_RenderDrawPoint(renderer, ANCHO_VENTANA / 2 + y - g, ALTO_VENTANA / 2 - x);
        SDL_RenderDrawPoint(renderer, ANCHO_VENTANA / 2 - y + g, ALTO_VENTANA / 2 - x);
    }
}

    // --- Tapa Central Negra (Relleno de Círculo) ---
    const int RADIO_TAPA = 30; // Tamaño de la tapa central

    for (int y = -RADIO_TAPA; y <= RADIO_TAPA; y++) {
        int x_limit = (int)sqrt(RADIO_TAPA * RADIO_TAPA - y * y);
        SDL_RenderDrawLine(renderer, ANCHO_VENTANA / 2 - x_limit, ALTO_VENTANA / 2 + y, ANCHO_VENTANA / 2 + x_limit, ALTO_VENTANA / 2 + y);
    }

    return true;*/
}

void renderizarAtras(SDL_Renderer* renderer, Texto* info_boton, SDL_Rect* rect) {
    SDL_Surface* sup = TTF_RenderText_Blended(info_boton->fuente, "J", COLOR_TITULO);
    if(!sup) {
        fprintf(stderr, "error al crear superficie para el boton atras: %s\n", TTF_GetError());
        return;
    }

    info_boton->img = SDL_CreateTextureFromSurface(renderer, sup);
    if(!info_boton->img) {
        fprintf(stderr, "error al crear textura para boton atras: %s\n", SDL_GetError());
        return;
    }

    info_boton->rect.x = rect->x + (rect->w - sup->w) / 2;
    info_boton->rect.y = rect->y + (rect->h - sup->h) / 2;
    info_boton->rect.w = sup->w;
    info_boton->rect.h = sup->h;

    SDL_RenderCopy(renderer, info_boton->img, NULL, &info_boton->rect);
    SDL_FreeSurface(sup);
    SDL_DestroyTexture(info_boton->img);
}

void renderizarTxt(SDL_Renderer* renderer, Texto* texto, const char* mensaje, SDL_Rect* rect, SDL_Color color) {
    if(mensaje == NULL || strlen(mensaje) == 0)
        return;

    SDL_Surface* sup = TTF_RenderText_Blended(texto->fuente, mensaje, color);
    if(!sup) {
        fprintf(stderr, "error al crear superficie para el texto: %s\n", TTF_GetError());
        return;
    }

    texto->img = SDL_CreateTextureFromSurface(renderer, sup);
    if(!texto->img) {
        fprintf(stderr, "error al crear textura para texto: %s\n", SDL_GetError());
        return;
    }

    texto->rect.x = rect->x + (rect->w - sup->w) / 2;
    texto->rect.y = rect->y + (rect->h - sup->h) / 2;
    texto->rect.w = sup->w;
    texto->rect.h = sup->h;

    SDL_RenderCopy(renderer, texto->img, NULL, &texto->rect);
    SDL_FreeSurface(sup);
    SDL_DestroyTexture(texto->img);
}

void renderizarTitulo(SDL_Renderer* renderer, Texto* texto, const char* mensaje, SDL_Rect* rect) {
    if(mensaje == NULL || strlen(mensaje) == 0)
        return;

    SDL_Surface* sup = TTF_RenderText_Blended(texto->fuente, mensaje, COLOR_TITULO);
    if(!sup) {
        fprintf(stderr, "error al crear superficie para el texto: %s\n", TTF_GetError());
        return;
    }

    texto->img = SDL_CreateTextureFromSurface(renderer, sup);
    if(!texto->img) {
        fprintf(stderr, "error al crear textura para texto: %s\n", SDL_GetError());
        return;
    }

    texto->rect.w = sup->w;
    texto->rect.h = sup->h;
    texto->rect.x = (ANCHO_VENTANA - texto->rect.w) / 2;
    texto->rect.y = PADDING_TITULO;

    SDL_RenderCopy(renderer, texto->img, NULL, &texto->rect);
    SDL_FreeSurface(sup);
    SDL_DestroyTexture(texto->img);
}

void finalizar(Juego* juego) {
    Mix_HaltMusic();
    Mix_HaltChannel(-1);
    Mix_FreeMusic(juego->musica);
    Mix_FreeChunk(juego->a_sonido);
    SDL_DestroyTexture(juego->titulo.img);
    TTF_CloseFont(juego->titulo.fuente);
    SDL_DestroyTexture(juego->fondo);
    SDL_DestroyRenderer(juego->renderer);
    SDL_DestroyWindow(juego->ventana);
    Mix_CloseAudio();
    Mix_Quit();
    TTF_Quit();
    SDL_Quit();
    free(juego);
    exit(EXIT_SUCCESS);
}
