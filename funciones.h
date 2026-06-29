typedef struct
{
    float co2;
    float so2;
    float no2;
    float pm25;
}Contaminantes;

typedef struct
{
    float temperatura;
    float humedad;
    float velocidadViento;
}Clima;

typedef struct {
    int idZona;
    char nombreZona[50];
    Contaminantes contaminantesActuales;
    Clima climaActual;
    Contaminantes historial30Dias[30];
    Contaminantes prediccion24h;
}Zona;

int menu ();
void crearZona (int contZonas);
void registrarLecturas ();
void calcularPromediosHistoricos ();
void prediccionDeContaminantes ();
void mostrarReporteEstado ();
void leerCadena (char *cadena, int longitud);
int contarZonas ();
float validarNum (float inicio, float final);