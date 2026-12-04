/**
 * @file startup.c
 * @brief Démarrage SAMV70
 * 
 * @author PortableStick
 * @date 2026-12-04
 */

/* ===== Includes ===== */

#include <stdint.h>

/* ===== Private defines ===== */

/* ===== Private types ===== */

typedef void (*handler_t)(void);

/* ===== Private variables ===== */

/* ===== Private function declarations ===== */

__attribute__((noreturn))
void Reset_Handler(void);

void Default_Handler(void);
void HardFault_Handler(void);

int main(void);

/* ===== Linker script symbols ==== */

extern uint32_t _sdata[], _edata[], _sidata[];
extern uint32_t _sbss[], _ebss[];
extern uint32_t _sstack[], _estack[];

/* ===== Vector table ===== */

__attribute__((section(".vectors")))
const handler_t vectors[16] = {
    [0] = (handler_t)_estack,
    [1] = Reset_Handler,
    [2] = Default_Handler,
    [3] = HardFault_Handler,
    [4] = Default_Handler,
    [5] = Default_Handler,
    [6] = Default_Handler,
    /* 7, 8, 9, 10 et 13 sont réservés par le CPU */
    [7] = 0,
    [8] = 0,
    [9] = 0,
    [10] = 0,
    [11] = Default_Handler,
    [12] = Default_Handler,
    [13] = 0,
    [14] = Default_Handler,
    [15] = Default_Handler,
};

/* ===== Public functions ===== */

/* ===== Private functions ===== */

/**
 * @brief Appelé quand reset ou démarrage
 * 
 */
void Reset_Handler(void) {

    uint32_t *src = _sidata;
    uint32_t *dst = _sdata;
    
    /* On copie data en RAM */
    
    while (dst < _edata) {
        *dst = *src;

        dst++;
        src++;
    }

    /* On met bss à 0 */

    uint32_t *start_bss = _sbss;

    while (start_bss < _ebss) {
        *start_bss = 0;

        start_bss++;
    }

    /* On appelle main */

    main();

    /* On boucle au cas où main retourne */

    while (1) {}
}

/**
 * @brief Appelé par les interruptions non utilisées
 * 
 */
void Default_Handler(void) {
    
    while (1) {}
}

/**
 * @brief Appelé quand code plante
 * 
 */
void HardFault_Handler(void) {

    while (1) {}
}