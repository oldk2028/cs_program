#include "EventBus.h"
EventBus::EventBus(QObject *parent):QObject(patren){ }
EventBus *EventBus::instance(){
    static EventBus bus;
    return &bus;
}