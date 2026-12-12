#ifndef __SAT_SYSTEM_HPP__
#define __SAT_SYSTEM_HPP__

#include <modeling/devs/coupled.hpp>

#ifdef EMBED
    #include "../../IO_Models/accelerometerInput.hpp"
    #include "../../IO_Models/digitalInput.hpp"
    #include "../../IO_Models/digitalOutput.hpp"
    #include "../../IO_Models/joystickInput.hpp"
    #include "../../IO_Models/lcdOutput.hpp"
    #include "../../IO_Models/lightSensorInput.hpp"
    #include "../../IO_Models/microphoneInput.hpp"
    #include "../../IO_Models/pwmOutput.hpp"
    #include "../../IO_Models/temperatureSensorInput.hpp"
#else
    #include <lib/iestream.hpp>
#endif

#include <sat.hpp>

namespace cadmium::leo {
    class satSystem : public Coupled {
        public:
        satSystem(const std::string& id): Coupled(id){

            auto sat = addComponent<Sat>("sat");

        #ifdef EMBED
            // Declare and initialize all embedded input/output models
            auto digitalOutput = addComponent<DigitalOutput>("digitalOutput",GPIO_PORT_P1,GPIO_PIN0);

            // Connect IO models with coupling to the system
            addCoupling(sat->beam_out,digitalOutput->in);
        #endif

            //no input file because the SAT has no inputs
        }
    };
}

#endif // __SAT_SYSTEM_HPP__
