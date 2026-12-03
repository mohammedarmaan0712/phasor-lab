#include <iostream>    // input and output
#include <complex>     // phasors
#include <cmath>       // sqrt, cos, exp
#include <vector>      // lists of samples
#include <string>      // text

using namespace std;
using namespace std::complex_literals;

/*
objective:
to create a calculator that takes in the following inputs
1. resistors
2. capacitors, inductors, and both (eventually)
3. a source voltage function (a cosine or sine)
4. in series initially followed by in parallel and then in both

and computes one or more of the following
1. the time dependent voltage across capacitor function
2. the time dependent current function



*/

class trig_wave_func{
    private:
        double angular_frequency;
        double phase_shift;
        double amplitude;
        bool is_cos;
    public:
        trig_wave_func(double angular_frequency_init, double phase_shift_in,
                double amplitude_in, bool is_cos_in){
            angular_frequency = angular_frequency_init;
            amplitude = amplitude_in;
            if (is_cos_in){phase_shift =  phase_shift_in;}            
            else {phase_shift = phase_shift_in + std::acos(-1.0) / 2.0;}
        }
        double at(double time_in){
            return amplitude * cos(angular_frequency*time_in + phase_shift);
        }
        double get_phase_shift(){return phase_shift;}
        double get_amplitude(){return amplitude;}
        double get_angular_frequency(){return angular_frequency;}
};

//create a RC circuit function with one resistor and one capacitor
//scale up later

class circuit{
    private:
        trig_wave_func source_voltage_function;
        double resistor_resistance;
        double capacitor_capacitance;
        complex<double> source_voltage_phasor, current_phasor, impedence;
    public:
        circuit(trig_wave_func source_voltage_function_in, double resistor_resistance_in,
                double capacitor_capacitance_in): 
            source_voltage_function{source_voltage_function_in},
            resistor_resistance{resistor_resistance_in},
            capacitor_capacitance{capacitor_capacitance_in}{
                impedence = resistor_resistance+ 1.0/(1i*source_voltage_function.get_angular_frequency()*capacitor_capacitance);
                generatre_phasors();
            }
        void generatre_phasors(){
            source_voltage_phasor = std::polar(source_voltage_function.get_amplitude(),
                 source_voltage_function.get_phase_shift()); 
            current_phasor = source_voltage_phasor/impedence;
        }
        trig_wave_func get_current_func(){
            return trig_wave_func(source_voltage_function.get_angular_frequency(),
                    std::arg(current_phasor), std::abs(current_phasor), true);
        }
        trig_wave_func get_voltage_func(){
            return trig_wave_func(source_voltage_function.get_angular_frequency(),
                    std::arg(current_phasor), std::abs(current_phasor), true);
        }
};


int main()
{
    try {
        trig_wave_func v_source = trig_wave_func(5000, 3.14, 5, true);
        circuit test = circuit(v_source, 1000, 2e-7);
        trig_wave_func current_func = test.get_current_func();
        cout << "current amplitude: " << current_func.get_amplitude() << endl;
        cout << "current phase shift: " << current_func.get_phase_shift() << endl;
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}