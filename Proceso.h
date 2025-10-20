#ifndef PROCESO_H
#define PROCESO_H

#include <string>

class Proceso {
private:
    // Atributos base del proceso
    string id;       
    int burstTime;        
    int arrivalTime;      
    int queueID;          
    int priority;         

    // Atributos de seguimiento (para la simulación)
    int remainingTime;    
    int startTime;        
    int finishTime;   
    int waitingTime;
    int turnAroundTime;   

public:
    // Constructor
    inline Proceso(std::string id, int bt, int at, int q, int p) 
        : id(id), burstTime(bt), arrivalTime(at), queueID(q), priority(p), 
        remainingTime(bt), startTime(-1), finishTime(-1), waitingTime(0), turnAroundTime(0) {}

    // Métodos (Getters) para acceder a los atributos
    string getId() const { return id; }
    int getBurstTime() const { return burstTime; }
    int getArrivalTime() const { return arrivalTime; }
    int getQueueID() const { return queueID; }
    int getPriority() const { return priority; }
    int getStartTime() const { return startTime; }
    int getFinishTime() const { return finishTime; }
    int getWt() const { return waitingTime; }
    int getTat() const { return turnAroundTime; }

    // Métodos para la simulación
    int getRemainingTime() const { return remainingTime; }
    void setStartTime(int time) { startTime = time; }
    void setFinishTime(int time) { finishTime = time; }
    void setBurstTime(int time) {burstTime = time; }
    void execute(int tiempoEjecucion){
        remainingTime -= tiempoEjecucion; // para RR, modifica el tiempo restante.
    }; 
    bool isFinished() const { return remainingTime <= 0; }
    void setWaitingTime(int time) {waitingTime = time; }
    void setTat(int time) {turnAroundTime = time; }
};

#endif // PROCESO_H