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

/* -- Watchdog WDT R/W -- */
#define WDT_BASE    0x400E1850u    /* Adresse registre du watchdog WDT */

#define MR_REG_OFF  0x04u   /* Offset registre mode */
#define WDDIS_BIT   15      /* Bit 15 : 1 = watchdog éteint */

#define WDT_MR_REG  REG(WDT_BASE + MR_REG_OFF)     /* Registre mode du watchdog WDT */

/* -- Power management controller WO -- */
#define PMC_BASE        0x400E0600u /* Adresse registre du power management controller */

#define PCER0_REG_OFF   0x10u   /* Offset registre peripheral clock enable  0 */
#define PID10_BIT       10  /* Bit 10 : 1 = Activer PIOA */

#define PMC_PCER0_REG   REG(PMC_BASE + PCER0_REG_OFF)  /* Registre peripheral clock enable 0 */

/* -- Parallel I/O controller WO -- */
#define PIOA_BASE        0x400E0E00u /* Adresse registre du PIOA */

#define PER_REG_OFF   0x00u   /* Offset registre PIOA enable register */
#define PA11_BIT       11  /* Bit 11 : 1 = PIN PA11 en tant que GPIO  */

#define PIOA_PER_REG   REG(PIOA_BASE + PER_REG_OFF)  /* Registre PIOA enable register */

/* ===== Private types ===== */
 
/* ===== Private variables ===== */

/* ===== Private function declarations ===== */

static void reg_set_bit(volatile uint32_t *reg, uint8_t bit_pos);
static void reg_write_bit(volatile uint32_t *reg, uint8_t bit_pos);

/* ===== Public functions ===== */
 
int main(void) {

    /* Initialisation */

    reg_set_bit(&WDT_MR_REG, WDDIS_BIT);

    reg_write_bit(&PMC_PCER0_REG, PID10_BIT);

    reg_write_bit(&PIOA_PER_REG, PA11_BIT);

    /* Tâche de fond */
    while (1) {

    }
}

/* ===== Private functions ===== */

/**
 * @brief Sert à set un bit sur un registre R/W (conserve les autres bits)
 * 
 * @param reg : registre
 * @param bit_pos  : position du bit de 0 à 31
 */
static void reg_set_bit(volatile uint32_t *reg, uint8_t bit_pos) {
    *reg |= (1u << bit_pos);
}

/**
 * @brief Sert à écrire un bit 1 sur les registres WO set_clear 
 * (ne conserve PAS les autres bits, les mets à 0)
 * 
 * @param reg : registre
 * @param bit_pos  : position du bit de 0 à 31
 */
static void reg_write_bit(volatile uint32_t *reg, uint8_t bit_pos){
    *reg = (1u << bit_pos);
}