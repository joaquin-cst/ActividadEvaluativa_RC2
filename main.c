#include <stdio.h>
#include <string.h>
#include "funciones.h"

int main (int argc, char *argv[]) {
    int opc;
    int contZonas=0;
    do {
        contZonas = contarZonas();
        opc = menu();
        switch (opc) {
            case 1:
                crearZona(contZonas);
                break;
            case 2:
                if (contZonas<5){
                    printf("\n Se deben registrar al menos 5 zonas antes de poder continuar\n");
                } else {
                    registrarLecturas();
                }
                break;
            case 3:
                if (contZonas<5){
                    printf("\n Se deben registrar al menos 5 zonas antes de poder continuar\n");
                } else {
                    calcularPromediosHistoricos();
                }
                break;
            case 4:
                if (contZonas<5){
                    printf("\n Se deben registrar al menos 5 zonas antes de poder continuar\n");
                } else {
                    prediccionDeContaminantes();
                }
                break;
            case 5:
                if (contZonas<5){
                    printf("\n Se deben registrar al menos 5 zonas antes de poder continuar\n");
                } else {
                    mostrarReporteEstado();
                }
                break;
            case 6:
                printf("\n ===========================");
                printf("\n ========   ADIOS   ========");
                printf("\n ===========================");
                break;
            default:
                printf("\n Opción no válida\n");
                break;
        }
    } while (opc != 6);
    return 0;
}