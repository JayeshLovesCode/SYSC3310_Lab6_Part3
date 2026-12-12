#ifndef __ODU_SYSTEM_HPP__
#define __ODU_SYSTEM_HPP__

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

#include <odu.hpp>

namespace cadmium::leo {
    class oduSystem : public Coupled {
        public:
        oduSystem(const std::string& id): Coupled(id){

            auto odu = addComponent<Odu>("odu");

        #ifdef EMBED
            auto digitalInput = addComponent<DigitalInput>("digitalInput",GPIO_PORT_P1,GPIO_PIN1);
            auto digitalOutput = addComponent<DigitalOutput>("digitalOutput",GPIO_PORT_P1,GPIO_PIN0);
            addCoupling(digitalInput->out,odu->beam_in);
            addCoupling(odu->signal_out,digitalOutput->in);
        #else
            auto textInput = addComponent<cadmium::lib::IEStream<bool>>("textInput","input.txt");
            addCoupling(textInput->out,odu->beam_in);
        #endif
        }
    };
}

#endif // __ODU_SYSTEM_HPP__
