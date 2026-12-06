#ifndef TANQUE_H
#define TANQUE_H

class Tanque {
    public:
        Tanque(float distanciaFundoCm, float raioInternoCm);

        float calcularAltura(float distanciaCm) const;
        float calcularVolumeCm3(float alturaCm) const;
        float calcularLitros(float distanciaCm) const;

        float getAlturaTotal() const;
        float getAreaBase() const;

    private:
        float distanciaFundoCm;
        float areaBaseCm2;
        static constexpr float PI = 3.14159265f;
};

#endif