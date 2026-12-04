/**
 * @file main.c
 * @brief Test clignotage LED
 * 
 * @author PortableStick
 * @date 2026-12-04
 */

/* ===== Includes ===== */

#include <stdint.h>
 
/* ===== Private defines ===== */

#define REG(addr)   (*(volatile uint32_t *)(addr))  /* Accéder au registre par son adresse */

#define MR_REG_OFF  0x04u   /* Offset registre mode */
#define WDDIS_BIT   15      /* Bit 15 : 1 = watchdog éteint */

#define WDT_BASE    0x400E1850u    /* Adresse registre du watchdog 1 */

#define WDT_MR_REG  REG(WDT_BASE + MR_REG_OFF)     /* Registre mode du watchdog 1 */

/* ===== Private types ===== */
 
/* ===== Private variables ===== */
 
/* ===== Private function declarations ===== */

static void reg_set_bit(volatile uint32_t *reg, uint8_t bit_pos);

/* ===== Public functions ===== */
 
 
/* ===== Private functions ===== */

int main(void) {

    /* Initialisation */

    reg_set_bit(&WDT_MR_REG, WDDIS_BIT);

    while (1) {}
}

static void reg_set_bit(volatile uint32_t *reg, uint8_t bit_pos) {
    *reg |= (1u << bit_pos);
}