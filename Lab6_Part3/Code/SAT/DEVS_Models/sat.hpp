#ifndef __SAT_HPP__
#define __SAT_HPP__

#include <modeling/devs/atomic.hpp>

#if !defined NO_LOGGING || !defined EMBED
    #include <iostream>
#endif

namespace cadmium::leo {

    // the states of the satellite
    enum SatPhase {SAT_PASSIVE,
                   SAT_ILLUMINATE};

    struct SatState {
        double sigma;
        SatPhase phase;
        SatState(): sigma(0), phase(SAT_PASSIVE) {}
    };

#if !defined NO_LOGGING || !defined EMBED
    std::ostream& operator<<(std::ostream &out, const SatState& state) {
        if (state.phase == SAT_PASSIVE)
            out << "{phase: passive, sigma: " << state.sigma << "}";
        else
            out << "{phase: illuminate, sigma: " << state.sigma << "}";
        return out;
    }
#endif

    //SAT atomic model
    class Sat : public Atomic<SatState> {
     public:
        Port<bool> beam_out;
        double passiveTime;
        double illuminateTime;

        Sat(const std::string& id): Atomic<SatState>(id, SatState()) {
            beam_out = addOutPort<bool>("beam_out");
            passiveTime = 3.0;
            illuminateTime = 2.0;
            state.sigma = passiveTime;
        }

        //passive -> illuminate, illuminate -> passive
        void internalTransition(SatState& state) const override {
            if (state.phase == SAT_PASSIVE) {
                state.phase = SAT_ILLUMINATE;
                state.sigma = illuminateTime;
            } else {
                state.phase = SAT_PASSIVE;
                state.sigma = passiveTime;
            }
        }

        // the SAT has no inputs so nothing to do
        void externalTransition(SatState& state, double e) const override {
        }

        void output(const SatState& state) const override {
            if (state.phase == SAT_PASSIVE)
                beam_out->addMessage(true);
            else
                beam_out->addMessage(false);
        }

        [[nodiscard]] double timeAdvance(const SatState& state) const override {
            return state.sigma;
        }
    };
}

#endif // __SAT_HPP__
