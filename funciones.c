#include <stdio.h>
#include <string.h>
#include "funciones.h"

int menu () {
    int opc;
    printf("\n\n ===================================================================================");
    printf("\n SISTEMA INTEGRAL DE GESTION Y PREDICCION DE CONTAMINACION DEL AIRE EN ZONAS URBANAS ");
    printf("\n ===================================================================================");
    printf("\n 1. Crear nueva zona");
    printf("\n 2. Registrar lecturas");
    printf("\n 3. Analizar promedios historicos (30 dias) de una zona");
    printf("\n 4. Predicciones de contaminantes (24 horas) de una zona");
    printf("\n 5. Mostrar reporte de estado");
    printf("\n 6. Salir");
    printf("\n >> ");
    opc=validarNum(1,6);
    return opc;
}

void crearZona (int contZonas) {
    FILE *archivo = fopen("zonas.dat", "ab");

    if (archivo == NULL) {
        printf("Error al abrir el archivo para guardar la zona.\n");
        return;
    }
    
    Zona zCreada;
    printf("\n ----- Crear Nueva Zona -----");
    zCreada.idZona = contZonas+1;
    printf("\n Ingrese el nombre de la zona: ");
    leerCadena(zCreada.nombreZona, 50);
    
    zCreada.contaminantesActuales.co2 = 0.0;
    zCreada.contaminantesActuales.so2 = 0.0;
    zCreada.contaminantesActuales.no2 = 0.0;
    zCreada.contaminantesActuales.pm25 = 0.0;
    zCreada.climaActual.temperatura = 0.0;
    zCreada.climaActual.humedad = 0.0;
    zCreada.climaActual.velocidadViento = 0.0;
   
    for (int i = 0; i < 30; i++) {
        zCreada.historial30Dias[i].co2 = 0.0;
        zCreada.historial30Dias[i].so2 = 0.0;
        zCreada.historial30Dias[i].no2 = 0.0;
        zCreada.historial30Dias[i].pm25 = 0.0;
    }

    zCreada.prediccion24h.co2 = 0.0;
    zCreada.prediccion24h.so2 = 0.0;
    zCreada.prediccion24h.no2 = 0.0;
    zCreada.prediccion24h.pm25 = 0.0;

    fwrite(&zCreada, sizeof(Zona), 1, archivo);
    fclose(archivo);
    printf("\n Zona creada exitosamente con ID: %d\n", zCreada.idZona);
}

void registrarLecturas () {
    printf("\n ----- Registrar lecturas -----");
    FILE *archivo=fopen("zonas.dat","rb+");
    if (archivo==NULL){
        printf("\n No se pudo abrir el archivo de zonas.\n");
        return;
    }

    Zona zRegistro;
    int encontrado=0;
    int posicion=0;
    int contZonas=contarZonas();
    while (fread(&zRegistro, sizeof(Zona), 1, archivo) == 1) {
        printf("\n ID: %d | Nombre: %s", zRegistro.idZona, zRegistro.nombreZona);
    }

    printf("\n Ingrese el ID de la zona para registrar las lecturas: ");
    int idZona=validarNum(1,contZonas);
    fseek(archivo, 0, SEEK_SET);

    while (1) { 
        posicion = ftell(archivo); 
        
        if (fread(&zRegistro, sizeof(Zona), 1, archivo) != 1) {
            break;
        }

        if (zRegistro.idZona == idZona) {
            encontrado = 1;
            break;
        }
    }

    if (encontrado==0){
        printf("\n No se encontro la zona con ID: %d\n", idZona);
        fclose(archivo);
        return;
    } else {
        printf("\n Ingrese los niveles actuales de contaminantes (ppm=partes por millon, ug/m3=microgramos por metro cubico): ");
        printf("\n CO2 (ppm): ");
        zRegistro.contaminantesActuales.co2 = validarNum(0, 10000);
        printf("\n SO2 (ug/m3): ");
        zRegistro.contaminantesActuales.so2 = validarNum(0, 1000);
        printf("\n NO2 (ug/m3): ");
        zRegistro.contaminantesActuales.no2 = validarNum(0, 1000);
        printf("\n PM2.5 (ug/m3): ");
        zRegistro.contaminantesActuales.pm25 = validarNum(0, 1000);

        printf("\n\n ----- ALERTAS -----");
        int hayAlerta = 0;
        if (zRegistro.contaminantesActuales.co2 > 1000) {
            printf("\n [!] ALERTA: El nivel de CO2 excede los limites seguros (1000 ppm).");
            hayAlerta = 1;
        } 
        if (zRegistro.contaminantesActuales.so2 > 40) {
            printf("\n [!] ALERTA: El nivel de SO2 excede los limites seguros (40 ug/m3).");
            hayAlerta = 1;
        } 
        if (zRegistro.contaminantesActuales.no2 > 25) {
            printf("\n [!] ALERTA: El nivel de NO2 excede los limites seguros (25 ug/m3).");
            hayAlerta = 1;
        } 
        if (zRegistro.contaminantesActuales.pm25 > 15) {
            printf("\n [!] ALERTA: El nivel de PM2.5 excede los limites seguros (15 ug/m3).");
            hayAlerta = 1;
        }
        if (hayAlerta == 0) {
            printf("\n Los niveles de contaminantes estan dentro de los limites seguros.");
        }

        printf("\n\n ----- RECOMENDACIONES -----");
        if (zRegistro.contaminantesActuales.co2 > 1000 ||
            zRegistro.contaminantesActuales.so2 > 40 ||
            zRegistro.contaminantesActuales.no2 > 25 ||
            zRegistro.contaminantesActuales.pm25 > 15) {
            printf("\n Se requiere implementar medidas de mitigacion inmediatas, como:");
            printf("\n - Restringir el trafico vehicular mediante pico y placa");
            printf("\n - Evitar actividades al aire libre en esa zona.");
            printf("\n - Usar mascarillas de proteccion.");
            printf("\n - Mantener las ventanas cerradas.");
        } else {
            printf("\n No se requieren medidas de mitigacion en este momento.");
        }

        printf("\n\n Ingrese los datos climaticos actuales: ");
        printf("\n Temperatura (C): ");
        zRegistro.climaActual.temperatura = validarNum(0, 50);
        printf("\n Humedad (%%): ");
        zRegistro.climaActual.humedad = validarNum(0, 100);
        printf("\n Velocidad del viento (km/h): ");
        zRegistro.climaActual.velocidadViento = validarNum(0, 100);

        
        // Para actualizar el historial, recorremos las lecturas un espacio a la derecha (de atras hacia adelante)
        // Empezamos en el penultimo (28) y lo copiamos al ultimo (29)
        for (int i = 28; i >= 0; i--) {
            zRegistro.historial30Dias[i + 1] = zRegistro.historial30Dias[i];
        }

        // Insertamos la lectura nueva en la posicion mas cercana (indice 0)
        zRegistro.historial30Dias[0].co2 = zRegistro.contaminantesActuales.co2;
        zRegistro.historial30Dias[0].so2 = zRegistro.contaminantesActuales.so2;
        zRegistro.historial30Dias[0].no2 = zRegistro.contaminantesActuales.no2;
        zRegistro.historial30Dias[0].pm25 = zRegistro.contaminantesActuales.pm25;
        
        
        fseek(archivo, posicion, SEEK_SET); 
        fwrite(&zRegistro, sizeof(Zona), 1, archivo);

        printf("\n Lecturas registradas exitosamente para la zona %d\n", zRegistro.idZona);
    }

    fclose(archivo);
}



void calcularPromediosHistoricos () {
    FILE *archivo = fopen("zonas.dat", "rb");
    if (archivo == NULL) {
        printf("\n ERROR: No pudimos abrir el archivo de zonas.\n");
        return;
    }

    Zona zLeida;
    int encontrado=0;
    int posicion=0;
    int contZonas=contarZonas();
    while (fread(&zLeida, sizeof(Zona), 1, archivo) == 1) {
        printf("\n ID: %d | Nombre: %s", zLeida.idZona, zLeida.nombreZona);
    }

    printf("\n Ingrese el ID de la zona a analizar: ");
    int idZona=validarNum(1,contZonas);
    fseek(archivo, 0, SEEK_SET);

    while (1) { 
        posicion = ftell(archivo); 
        
        if (fread(&zLeida, sizeof(Zona), 1, archivo) != 1) {
            break;
        }

        if (zLeida.idZona == idZona) {
            encontrado = 1;
            break;
        }
    }

    if (encontrado==0){
        printf("\n No se encontro la zona con ID: %d\n", idZona);
        fclose(archivo);
        return;
    } else {
        float promedioCO2 = 0.0, promedioSO2 = 0.0, promedioNO2 = 0.0, promedioPM25 = 0.0;
        int diasConDatos = 0;

        for (int i = 0; i < 30; i++) {
            if (zLeida.historial30Dias[i].co2 != 0 ||
                zLeida.historial30Dias[i].so2 != 0 ||
                zLeida.historial30Dias[i].no2 != 0 ||
                zLeida.historial30Dias[i].pm25 != 0) {

                promedioCO2 += zLeida.historial30Dias[i].co2;
                promedioSO2 += zLeida.historial30Dias[i].so2;
                promedioNO2 += zLeida.historial30Dias[i].no2;
                promedioPM25 += zLeida.historial30Dias[i].pm25;
                diasConDatos++;
            }
            
        }

        if (diasConDatos == 0) {
            printf("\n No hay datos historicos registrados para la zona %d (%s).\n", zLeida.idZona, zLeida.nombreZona);
            fclose(archivo);
            return;
        }

        promedioCO2 /= diasConDatos;
        promedioSO2 /= diasConDatos;
        promedioNO2 /= diasConDatos;
        promedioPM25 /= diasConDatos;

        printf("\n ------ Promedios historicos para la zona '%s'------", zLeida.nombreZona);
        printf("\n ------ Basado en los ultimos %d dias ------", diasConDatos);
        printf("\n CO2: %.2f ppm", promedioCO2);
        if (promedioCO2 > 1000) {
            printf("\n ALERTA: El promedio de CO2 excede los limites seguros (1000 ppm)");
        }
        printf("\n SO2: %.2f ug/m3", promedioSO2);
        if (promedioSO2 > 40) {
            printf("\n ALERTA: El promedio de SO2 excede los limites seguros (40 ug/m3)");
        }
        printf("\n NO2: %.2f ug/m3", promedioNO2);
        if (promedioNO2 > 25) {
            printf("\n ALERTA: El promedio de NO2 excede los limites seguros (25 ug/m3)");
        }
        printf("\n PM2.5: %.2f ug/m3", promedioPM25);
        if (promedioPM25 > 15) {
            printf("\n ALERTA: El promedio de PM2.5 excede los limites seguros (15 ug/m3)");
        }

        if (promedioCO2 >= 1000 ||
            promedioSO2 >= 40 ||
            promedioNO2 >= 25 ||
            promedioPM25 >= 15) {
            printf("\n\n ---------- RECOMENDACIONES ----------");
            printf("\n El analisis general indica mala calidad del aire en %s\n", zLeida.nombreZona);
            printf("\n Se recomienda evaluar medidas de contencion a largo plazo, como:");
            printf("\n - Incentivos de transporte alternativo (bicicletas, transporte publico).");
            printf("\n - Regulaciones industriales en la zona.");
            printf("\n - Regulaciones de trafico vehicular.");
        } else {
            printf("\n\n ------- EXITO -------");
            printf("\n Los niveles de contaminantes estan dentro de los limites seguros.\n");
        }
    }
    fclose(archivo);
}


void prediccionDeContaminantes () {
    FILE *archivo = fopen("zonas.dat", "rb+");
    if (archivo == NULL) {
        printf("\n ERROR: No pudimos abrir el archivo de zonas.\n");
        return;
    }

    Zona zPredict;
    int encontrado=0;
    int posicion=0;
    int contZonas=contarZonas();

    while (fread(&zPredict, sizeof(Zona), 1, archivo) == 1) {
        printf("\n ID: %d | Nombre: %s", zPredict.idZona, zPredict.nombreZona);
    }

    printf("\n Ingrese el ID de la zona para realizar la prediccion: ");
    int idZona=validarNum(1,contZonas);
    fseek(archivo, 0, SEEK_SET);

    while (1) { 
        posicion = ftell(archivo); 
        
        if (fread(&zPredict, sizeof(Zona), 1, archivo) != 1) {
            break;
        }

        if (zPredict.idZona == idZona) {
            encontrado = 1;
            break;
        }
    }

    if (encontrado==0){
        printf("\n No se encontro la zona con ID: %d\n", idZona);
        fclose(archivo);
        return;
    } else {
        //Calculo basado en factores climaticos y un promedio ponderado de los ultimos 3 dias
        //50% hoy, 30% ayer, 20% hace 2 dias
        float baseCO2 = (zPredict.historial30Dias[0].co2 * 0.5) +
                            (zPredict.historial30Dias[1].co2 * 0.3) +
                            (zPredict.historial30Dias[2].co2 * 0.2);
        float baseSO2 = (zPredict.historial30Dias[0].so2 * 0.5) +
                            (zPredict.historial30Dias[1].so2 * 0.3) +
                            (zPredict.historial30Dias[2].so2 * 0.2);
        float baseNO2 = (zPredict.historial30Dias[0].no2 * 0.5) +
                            (zPredict.historial30Dias[1].no2 * 0.3) +
                            (zPredict.historial30Dias[2].no2 * 0.2);
        float basePM25 = (zPredict.historial30Dias[0].pm25 * 0.5) +
                            (zPredict.historial30Dias[1].pm25 * 0.3) +
                            (zPredict.historial30Dias[2].pm25 * 0.2);

        //Ajuste por factores climaticos
        float ajusteClima = 1.0;
        if (zPredict.climaActual.velocidadViento > 15) {
            ajusteClima -= 0.20; // Vientos mayores a 15 km/h diluyen los gases locales reduciendo su concentracion
        }
        if (zPredict.climaActual.humedad > 80) {
            ajusteClima += 0.15; // Humedad alta puede favorecer la conversion de estos contaminantes a otros mas nocivos (por ej, la lluvia acida)
                                 // Sin embargo, tambien puede ayudar a limpiar particulas como el PM2.5, pues absorben agua facilmente, lo que hace que se vuelvan pesadas y caigan al suelo
                                 // Por este motivo, representa un aumento climatico menor
        }
        if (zPredict.climaActual.temperatura > 30) {
            ajusteClima += 0.05; // Altas temperaturas favorecen la formacion de ozono troposferico, que es un contaminante secundario
        } else if (zPredict.climaActual.temperatura < 30){
            ajusteClima += 0.09; // Sin embargo, climas frios pueden impedir la convencion del aire, y por consecuencia, la dispersion de contaminantes
        }

        //Aplicamos el factor de ajuste climatico a los promedios
        zPredict.prediccion24h.co2 = baseCO2 * ajusteClima;
        zPredict.prediccion24h.so2 = baseSO2 * ajusteClima;
        zPredict.prediccion24h.no2 = baseNO2 * ajusteClima;
        zPredict.prediccion24h.pm25 = basePM25 * ajusteClima;

        printf("\n ----- Prediccion para las proximas 24 horas en '%s' -----", zPredict.nombreZona);
        printf("\n CO2: %.2f ppm", zPredict.prediccion24h.co2);
        if (zPredict.prediccion24h.co2 > 1000) {
            printf("\n ALERTA PPREVENTIVA: Se preve que los niveles de CO2 excederan los limites seguros (1000 ppm)");
        }
        printf("\n SO2: %.2f ug/m3", zPredict.prediccion24h.so2);
        if (zPredict.prediccion24h.so2 > 40) {
            printf("\n ALERTA PREVENTIVA: Se preve que los niveles de SO2 excederan los limites seguros (40 ug/m3)");
        }
        printf("\n NO2: %.2f ug/m3", zPredict.prediccion24h.no2);
        if (zPredict.prediccion24h.no2 > 25) {
            printf("\n ALERTA PREVENTIVA: Se preve que los niveles de NO2 excederan los limites seguros (25 ug/m3)");
        }
        printf("\n PM2.5: %.2f ug/m3", zPredict.prediccion24h.pm25);
        if (zPredict.prediccion24h.pm25 > 15) {
            printf("\n ALERTA PREVENTIVA: Se preve que los niveles de PM2.5 excederan los limites seguros (15 ug/m3)");
        }

        if (zPredict.prediccion24h.co2 >= 1000 ||
            zPredict.prediccion24h.so2 >= 40 ||
            zPredict.prediccion24h.no2 >= 25 ||
            zPredict.prediccion24h.pm25 >= 15) {
            printf("\n\n ---------- RECOMENDACIONES ----------");
            printf("\n Se sugiere implementar medidas de mitigacion preventivas, como:");
            printf("\n - Restringir el trafico vehicular mediante pico y placa");
            printf("\n - Emitir comunicados de alerta para los ciudadanos, con recomendaciones de seguridad.");
        } else {
            printf("\n\n ------- EXITO -------");
            printf("\n Se preve que la calidad del aire se mantenga estable mañana\n");
        }

        fseek(archivo, posicion, SEEK_SET);
        fwrite(&zPredict, sizeof(Zona), 1, archivo);
        printf("\n\n Datos de prediccion guardados exitosamente\n");
    }
    fclose(archivo);
}


void mostrarReporteEstado () {
    FILE *archivo = fopen("zonas.dat", "rb");
    if (archivo == NULL) {
        printf("\n ERROR: No pudimos abrir el archivo de zonas.\n");
        return;
    }

    Zona zReporte;
    int encontrado=-1;
    int posicion=0;
    int contZonas=contarZonas();
    printf("\n Ingrese el ID de la zona para ver su reporte de estado: ");
    printf("\n ID: 0 | Ver todas las zonas");
    while (fread(&zReporte, sizeof(Zona), 1, archivo) == 1) {
        printf("\n ID: %d | Nombre: %s", zReporte.idZona, zReporte.nombreZona);
    }
    printf("\n >> ");
    int idZona=validarNum(0,contZonas);
    fseek(archivo, 0, SEEK_SET);

    while (1) { 
        posicion = ftell(archivo); 
        
        if (idZona == 0) {
            encontrado = 0;
            break;
        }

        if (fread(&zReporte, sizeof(Zona), 1, archivo) != 1) {
            break;
        }

        if (zReporte.idZona == idZona) {
            encontrado = 1;
            break;
        }
    }

    if (encontrado==-1){
        printf("\n No se encontro la zona con ID: %d\n", idZona);
        fclose(archivo);
        return;
    } else if (encontrado == 0) {
        printf("\n ===== REPORTE DE ESTADO PARA TODAS LAS ZONAS =====");
        fseek(archivo, 0, SEEK_SET);
        while (fread(&zReporte, sizeof(Zona), 1, archivo) == 1) {
            printf("\n -------- ZONA: %s --------", zReporte.nombreZona);
            printf("\n Contaminantes actuales:");
            printf("\n CO2: %.2f ppm", zReporte.contaminantesActuales.co2);
            printf("\n SO2: %.2f ug/m3", zReporte.contaminantesActuales.so2);
            printf("\n NO2: %.2f ug/m3", zReporte.contaminantesActuales.no2);
            printf("\n PM2.5: %.2f ug/m3", zReporte.contaminantesActuales.pm25);

            printf("\n\n Clima actual:");
            printf("\n Temperatura: %.2f C", zReporte.climaActual.temperatura);
            printf("\n Humedad: %.2f %%", zReporte.climaActual.humedad);
            printf("\n Velocidad del viento: %.2f km/h", zReporte.climaActual.velocidadViento);

            printf("\n\n Prediccion para las proximas 24 horas:");
            printf("\n CO2: %.2f ppm", zReporte.prediccion24h.co2);
            printf("\n SO2: %.2f ug/m3", zReporte.prediccion24h.so2);
            printf("\n NO2: %.2f ug/m3", zReporte.prediccion24h.no2);
            printf("\n PM2.5: %.2f ug/m3\n", zReporte.prediccion24h.pm25);
        }
    } else {
        printf("\n ===== Reporte de estado para la zona '%s' =====", zReporte.nombreZona);
        printf("\n Contaminantes actuales:");
        printf("\n CO2: %.2f ppm", zReporte.contaminantesActuales.co2);
        printf("\n SO2: %.2f ug/m3", zReporte.contaminantesActuales.so2);
        printf("\n NO2: %.2f ug/m3", zReporte.contaminantesActuales.no2);
        printf("\n PM2.5: %.2f ug/m3", zReporte.contaminantesActuales.pm25);

        printf("\n\n Clima actual:");
        printf("\n Temperatura: %.2f C", zReporte.climaActual.temperatura);
        printf("\n Humedad: %.2f %%", zReporte.climaActual.humedad);
        printf("\n Velocidad del viento: %.2f km/h", zReporte.climaActual.velocidadViento);

        printf("\n\n Prediccion para las proximas 24 horas:");
        printf("\n CO2: %.2f ppm", zReporte.prediccion24h.co2);
        printf("\n SO2: %.2f ug/m3", zReporte.prediccion24h.so2);
        printf("\n NO2: %.2f ug/m3", zReporte.prediccion24h.no2);
        printf("\n PM2.5: %.2f ug/m3", zReporte.prediccion24h.pm25);
    }
    fclose(archivo);
}



int contarZonas () {
    int cont = 0;
    FILE *archivo = fopen("zonas.dat", "rb");
    if (archivo == NULL) {
        return 0;
    }

    Zona zona;
    while (fread(&zona, sizeof(Zona), 1, archivo) == 1) {
        cont++;
    }
    fclose(archivo);
    return cont;
}

void leerCadena (char *cadena, int longitud){
    int lenght;
    fgets(cadena, longitud, stdin);
    lenght=strlen(cadena)-1;
    cadena[lenght]='\0';
}

float validarNum (float inicio, float final){
    float n;
    float aux;
    do
    {
        aux=scanf("%f",&n);
        while ((getchar())!='\n');
        if (aux!=1 || n<inicio || n>final)
        {
            printf("ERROR: Ingreso incorrecto, vuelva a ingresar -> ");
        }
        
    } while (aux!=1 || n<inicio || n>final);
    return n;
}