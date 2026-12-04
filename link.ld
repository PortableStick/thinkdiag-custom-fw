ENTRY(Reset_Handler); /* Point d'entrée */

MEMORY
{
    flash   (rx)    : ORIGIN = 0x00400000, LENGTH = 0x100000
    ram     (rwx)   : ORIGIN = 0x20400000, LENGTH = 0x60000
}

STACK_SIZE = 0x2000; /* 8 ko de pile mémoire */
SECTIONS
{
    /* .text c'est pour les fonctions */
    .text :
    {
        KEEP(*(.vector*)) /* Garder la table de vecteur en mémoire */
        *(.text*)
    } > flash

    /* .rodata c'est pour les constantes */
    .rodata :
    {
        *(.rodata*)
        . = ALIGN(4);
    } > flash

    /* .bss c'est pour les variables globales non initialisées */
    .bss (NOLOAD) : /* NOLOAD = on réserve les adresses mais on y touche pas pour l'instant */
    {
        . = ALIGN(4);
        _sbss = .;
        *(.bss*)
        *(COMMON) /* Variable commune */
        . = ALIGN(4);
        _ebss = .;
    } > ram

    /* .stack c'est  la pile mémoire */
    .stack (NOLOAD) :
    {
        . = ALIGN(8);
        _sstack = .;
        . = . + STACK_SIZE;
        . = ALIGN(8);
        _estack = .;  
    } > ram

    /* .data c'est pour les variables globales initialisées */
    .data :
    {
        . = ALIGN(4);
        _sdata = .;
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } > ram AT > flash /* VMA en RAM et LMA en flash*/

    _sidata = LOADADDR(.data); /* LOADADDR renvoie l'addr LMA */
}