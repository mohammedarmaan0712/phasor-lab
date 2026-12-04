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

/*
create a class for circuit components with the following attributes
1. the impedence/resistance of the component
2. the type of component
3. a getter function that returns the impedence 
4. another getter that returns the resistance/capacitance/inductance of the component
5. another getter that returns the type of the component
*/

class component{
    private:
        complex<double> impedence;
        double value; //resistance, capacitance, or inductance
        
    public:
        enum component_type{resistor, capacitor, inductor} type;
    //ctor
        component(double value_in, component_type type_in){
            value = value_in;
            type = type_in;
        }
        //getters 
        complex<double> get_impedence(double angular_frequency){
            switch(type){
                case resistor:
                    return complex<double>(value, 0);
                case capacitor:
                    return complex<double>(0, -1/(angular_frequency * value));
                case inductor:
                    return complex<double>(0, angular_frequency * value);
            }
            return complex<double>(0, 0); //default case, should not happen
        }
        double get_value(){return value;}
        component_type get_type(){return type;}
};

class circuit{
    private:
        trig_wave_func source_voltage_function;
        vector<component> components;
        complex<double> source_voltage_phasor, current_phasor;
    public:
        circuit(trig_wave_func source_voltage_function_in, vector<component> components_in): 
            source_voltage_function{source_voltage_function_in},
            components{components_in}{
                generatre_phasors();
            }
        complex<double> calculate_impedence(){
            complex<double> impedence = 0;
            for (auto& comp : components){
                impedence += comp.get_impedence(source_voltage_function.get_angular_frequency());
            }
            return impedence;
        }
        void generatre_phasors(){
            source_voltage_phasor = std::polar(source_voltage_function.get_amplitude(),
                 source_voltage_function.get_phase_shift()); 
            current_phasor = source_voltage_phasor/calculate_impedence();
        }
        trig_wave_func get_current_func(){
            return trig_wave_func(source_voltage_function.get_angular_frequency(),
                    std::arg(current_phasor), std::abs(current_phasor), true);
        }
        complex<double> get_current_phasor(){return current_phasor;}
        complex<double> get_source_voltage_phasor(){return source_voltage_phasor;}
};


/*
next tasks
1. scale up to RL circuits and modify the circuit class to auto determine if it is RC or RL or both
2. reimplement the functions such that they work for both RC and RL circuits
3. scale up to more than one resistor and more than one capacitor and more than one inductor

*/

int main()
{
    try {
        trig_wave_func v_source = trig_wave_func(1000, 0.5, 20, true);
        vector<component> components = {component(30, component::resistor), 
                                        component(2.5e-5, component::capacitor), 
                                        component(0.08, component::inductor)};
        circuit test = circuit(v_source,components);
        trig_wave_func current_func = test.get_current_func();
        complex<double> volt_func = test.get_source_voltage_phasor();
        cout << "current amplitude: " << current_func.get_amplitude() << endl;
        cout << "current phase shift: " << current_func.get_phase_shift() << endl;
        cout << "voltage amplitude: " << std::abs(volt_func) << endl;
        cout << "voltage phase shift: " << std::arg(volt_func) << endl;
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}

