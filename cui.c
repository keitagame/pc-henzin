#include <stdio.h>
#include "pce.h"

int main(void) {
    static PCE pce;
    pce_init(&pce, NULL, 0);
    pce_reset(&pce);

    for (int i = 0; i < 10; i++) {
        pce_step(&pce);
    }

    printf("CUI frontend finished.\n");
    return 0;
}