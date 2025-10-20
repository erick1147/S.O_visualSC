#include <iostream>
using namespace std; 
#include <vector>
#include <algorithm>
#include <fstream>
#include <sstream>  
#include <limits>

#include "Proceso.h"

vector<Proceso> procesos;
vector<Proceso> procesosQ1;
vector<Proceso> procesosQ2;
vector<Proceso> procesosQ3;
int reloj = 0;

void leerProcesosDesdeArchivo(const string& nombreArchivo) {
    ifstream archivo(nombreArchivo);

    if (!archivo.is_open()) {
        cerr << "Error: No se pudo abrir el archivo de entrada " << nombreArchivo << endl;
    }

    string linea;
    while (getline(archivo, linea)) {
        if (linea.empty() || linea[0] == '#') {
            continue;
        }

        stringstream ss(linea);
        string token;
        
        string etiqueta;
        int bt, at, q, priority;

        if (!getline(ss, etiqueta, ';')) continue;
        if (!getline(ss, token, ';')) continue;
        bt = stoi(token); 
        if (!getline(ss, token, ';')) continue;
        at = stoi(token); 
        if (!getline(ss, token, ';')) continue;
        q = stoi(token); 
        if (!getline(ss, token)) continue; 
        priority = stoi(token); 

        Proceso nuevoProceso(etiqueta, bt, at, q, priority);
        procesos.push_back(nuevoProceso);
    }

    archivo.close();
}

bool compararPorArrivalTime(const Proceso& a, const Proceso& b) {
    return a.getArrivalTime() < b.getArrivalTime();
}

void ordenarEnColas(){
    //elige dos procesos, A y B, y pregunta si se debe poner el A antes que el B, con la funcion booleana respondemos esta solicitud.
    sort(procesos.begin(), procesos.end(), compararPorArrivalTime);
    for(int i=0; i<procesos.size();i++){
        if(procesos[i].getQueueID() == 1){
            procesosQ1.push_back(procesos[i]);
        }else if(procesos[i].getQueueID() == 2){
            procesosQ2.push_back(procesos[i]);
        }else if(procesos[i].getQueueID() == 3){
            procesosQ3.push_back(procesos[i]);
        }
    }
}
// Encuentra proceso por ID en el vector original y retorna un puntero para modificar directamente el original (no una copia)
Proceso* encontrarProcesoOriginal(const string& id) {
    for (size_t i = 0; i < procesos.size(); ++i) {
        if (procesos[i].getId() == id) {
            return &procesos[i];
        }
    }
    return nullptr;
}

void rrExecute(int quantum, vector<Proceso>& colaActual){
    while (!colaActual.empty()) {
        //ubicar proceso
        Proceso& procesoEnCola = colaActual.front();
        Proceso* procesoOriginal = encontrarProcesoOriginal(procesoEnCola.getId());
        if (procesoOriginal == nullptr) continue;
        
        //Recorrer el tiempo global hasta la llegada del proceso
        if (reloj < procesoOriginal->getArrivalTime()) {
            reloj = procesoOriginal->getArrivalTime();
        }
        //Definicion de cuanto tiempo se va a ejecutar este proceso
        int tiempoEjecucion = min(quantum, procesoOriginal->getRemainingTime());
        
        //Si es la primer vez que llega el proceso se llena la metrica correspondiente al RESPONSE TIME.
        if (procesoOriginal->getStartTime() == -1) { 
            procesoOriginal->setStartTime(reloj);
        }
        //Se resta lo que se ha ejecutado del tiempo restante del proceso ORIGINAL(usando el puntero) (NOTA: ver el metodo execute en la clase "Proceso")
        procesoOriginal->execute(tiempoEjecucion);
        //Se incrementa el tiempo global con el tiempo ejecutado.
        reloj += tiempoEjecucion;
        //Se usa el execute aqui tambien para actualizar el proceso que esta en el vector, pero esta vez de la cola especifica.
        procesoEnCola.execute(tiempoEjecucion);
        
        if (procesoOriginal->isFinished()) {

            //En este condicional se llenan las metricas y se borra el proceso del vector de la COLA.

            procesoOriginal->setFinishTime(reloj);
            int turnaroundTime = procesoOriginal->getFinishTime() - procesoOriginal->getArrivalTime();
            int waitingTime = turnaroundTime - procesoOriginal->getBurstTime();
            procesoOriginal->setWaitingTime(waitingTime);
            procesoOriginal->setTat(turnaroundTime);
            colaActual.erase(colaActual.begin());
        } else {

            //En este condicional se reubica el proceso al final de la cola, ya que aun no ha terminado

            Proceso procesoReencolado = colaActual.front();
            colaActual.erase(colaActual.begin());
            colaActual.push_back(procesoReencolado);
        }
    }
}

//Aqui comienzan las funciones correspondientes a la logica de SJF
//La siguiente funcion retorna el indice en el vector Q3 del proceso con duracion mas corta(se usará en la logica "sjfExecute").

int encontrarMenorSJF(const vector<Proceso>& cola){  
    int indiceMenor = -1;
    int minRemainingTime = numeric_limits<int>::max(); 
    
    for (size_t i = 0; i < cola.size(); ++i) {
        if (cola[i].getArrivalTime() <= reloj) {
            if (cola[i].getRemainingTime() < minRemainingTime) {
                minRemainingTime = cola[i].getRemainingTime();
                indiceMenor = i;
            }
        }
    }
    return indiceMenor;
}

void sjfExecute(vector<Proceso>& colaActual) {
    
    while (!colaActual.empty()) {
        
        //La siguiente variable y condicional interactuan con la funcion encontrarMenorSJF para manejar el caso en el que ningun proceso ha llegado.

        int indiceProceso = encontrarMenorSJF(colaActual);
        
        if (indiceProceso == -1) {
            int proximoArrival = numeric_limits<int>::max();
            for (const auto& p : colaActual) {
                if (p.getArrivalTime() > reloj && p.getArrivalTime() < proximoArrival) {
                    proximoArrival = p.getArrivalTime();
                }
            }
            if (proximoArrival != numeric_limits<int>::max()) {
                reloj = proximoArrival;
                continue;//Siguiente iteracion
            }else {
                break;
            }
        }
        
        //Se obtiene el proceso original mediante el ID del proceso de la cola y puntero.
        string idProceso = colaActual[indiceProceso].getId();
        Proceso* procesoOriginal = encontrarProcesoOriginal(idProceso);
        //Se elimina de Q3 y si el proceso ya no existe, se salta de iteacion.
        if (procesoOriginal == nullptr) {
            colaActual.erase(colaActual.begin() + indiceProceso);
            continue;//Siguiente iteracion
        }
        colaActual.erase(colaActual.begin() + indiceProceso);
        
        //Se recorre el reloj global
        if (reloj < procesoOriginal->getArrivalTime()) {
            reloj = procesoOriginal->getArrivalTime();
        }

        //Se llenan las metricas con los setters del proceso original

        if (procesoOriginal->getStartTime() == -1) {
            procesoOriginal->setStartTime(reloj);
        }

        int tiempoEjecucion = procesoOriginal->getRemainingTime();
        procesoOriginal->execute(tiempoEjecucion); 
        reloj += tiempoEjecucion;
        
        procesoOriginal->setFinishTime(reloj);
        int turnaroundTime = procesoOriginal->getFinishTime() - procesoOriginal->getArrivalTime();
        int waitingTime = turnaroundTime - procesoOriginal->getBurstTime();
        procesoOriginal->setTat(turnaroundTime);
        procesoOriginal->setWaitingTime(waitingTime);
    }
}

void generarArchivoSalida(const string& nombreArchivoEntrada) {
    string nombreSalida = nombreArchivoEntrada;
    size_t pos = nombreSalida.find(".txt");
    if (pos != string::npos) {
        nombreSalida.insert(pos, "_output");  // mlq006.txt -> mlq006_output.txt
    } else {
        nombreSalida += "_output.txt";
    }
    
    ofstream archivoSalida(nombreSalida);  // Crea archivo NUEVO
    
    if (!archivoSalida.is_open()) {
        cerr << "Error: No se pudo crear el archivo de salida " << nombreSalida << endl;
        return;
    }
    
    archivoSalida << "# archivo: " << nombreArchivoEntrada << endl;
    archivoSalida << "# etiqueta; AT; BT; Q; Pr; WT; CT; RT; TAT" << endl;
    
    // Variables para acumular las métricas
    double sumaWT = 0, sumaCT = 0, sumaRT = 0, sumaTAT = 0;
    int totalProcesos = procesos.size();
    
    for (const auto& p : procesos) {  // Escribe cada proceso (orden original del archivo)
        
        archivoSalida << p.getId() << ";" 
                    << p.getArrivalTime() << "; "
                    << p.getBurstTime() << "; "
                    << p.getQueueID() << "; "
                    << p.getPriority() << "; "
                    << p.getWt() << "; "
                    << p.getFinishTime() << "; "  // CT = Finish Time
                    << p.getStartTime() << "; "
                    << p.getTat() << endl;
        
        // Acumular para promedios
        sumaWT += p.getWt();
        sumaCT += p.getFinishTime();
        sumaRT += p.getStartTime();
        sumaTAT += p.getTat();
    }
    
    // Calcular promedios
    double promedioWT = sumaWT / totalProcesos;
    double promedioCT = sumaCT / totalProcesos;
    double promedioRT = sumaRT / totalProcesos;
    double promedioTAT = sumaTAT / totalProcesos;
    
    // Escribir línea en blanco y promedios
    archivoSalida << "\n";
    archivoSalida << "WT=" << promedioWT << "; "
                << "CT=" << promedioCT << "; "
                << "RT=" << promedioRT << "; "
                << "TAT=" << promedioTAT << ";" << endl;
    
    archivoSalida.close();
    cout << "Archivo de salida generado: " << nombreSalida << endl;
}

void logica(const string& nombreArchivo) {
    leerProcesosDesdeArchivo(nombreArchivo);
    ordenarEnColas();
    rrExecute(1, procesosQ1);
    rrExecute(3, procesosQ2);
    sjfExecute(procesosQ3);
    generarArchivoSalida(nombreArchivo);
}

int main()
{
    string nombreArchivo = "mlq001.txt";//Se escribe aqui el nombre del txt que se quiera leer, debe estar en la carpeta
    
    logica(nombreArchivo);
    
    cout << "\n=== METRICAS ===" << endl;
    for (const auto& p : procesos) {
        cout << p.getId() 
            << " WT:" << p.getWt() 
            << " CT:" << p.getFinishTime() 
            << " RT:" << p.getStartTime()
            << " TAT:" << p.getTat() << endl;
    }
    
    return 0;
}