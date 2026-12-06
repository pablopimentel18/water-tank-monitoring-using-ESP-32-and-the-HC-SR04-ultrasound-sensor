#include "Tanque.h"

Tanque::Tanque(float distanciaFundoCm, float raioInternoCm)
    : distanciaFundoCm(distanciaFundoCm),
      areaBaseCm2(PI * raioInternoCm * raioInternoCm) {}

float Tanque::calcularAltura(float distanciaCm) const {
    float altura = this->distanciaFundoCm - distanciaCm;
    if (altura < 0.0f) {
        return 0.0f;
    }
    if (altura > this->distanciaFundoCm) {
        return this->distanciaFundoCm;
    }
    return altura;
}

float Tanque::calcularVolumeCm3(float alturaCm) const {
    return this->areaBaseCm2 * alturaCm;
}

float Tanque::calcularLitros(float distanciaCm) const {
    float altura = calcularAltura(distanciaCm);
    float volumeCm3 = calcularVolumeCm3(altura);
    return volumeCm3 / 1000.0f;
}

float Tanque::getAlturaTotal() const {
    return this->distanciaFundoCm;
}

float Tanque::getAreaBase() const {
    return this->areaBaseCm2;
}