#ifndef __ODU_HPP__
#define __ODU_HPP__

#include <modeling/devs/atomic.hpp>
#include <limits>

#if !defined NO_LOGGING || !defined EMBED
    #include <iostream>
#endif

namespace cadmium::leo {

    // the four states of the ODU
    enum OduPhase {ODU_PASSIVE,
                   ODU_ACQUIRE_LOCK,
                   ODU_TX_RX,
                   ODU_RELEASE_LOCK};

    struct OduState {
        double sigma;
        OduPhase phase;
        OduState(): sigma(0), phase(ODU_PASSIVE) {}
    };

#if !defined NO_LOGGING || !defined EMBED
    std::ostream& operator<<(std::ostream &out, const OduState& state) {
        if (state.phase == ODU_PASSIVE)
            out << "{phase: passive, sigma: " << state.sigma << "}";
        else if (state.phase == ODU_ACQUIRE_LOCK)
            out << "{phase: acquire_lock, sigma: " << state.sigma << "}";
        else if (state.phase == ODU_TX_RX)
            out << "{phase: tx_rx, sigma: " << state.sigma << "}";
        else
            out << "{phase: release_lock, sigma: " << state.sigma << "}";
        return out;
    }
#endif

    class Odu : public Atomic<OduState> {
     public:
        Port<bool> beam_in;
        Port<bool> signal_out;
        double acquireLockTime;
        double releaseLockTime;

        Odu(const std::string& id): Atomic<OduState>(id, OduState()) {
            beam_in = addInPort<bool>("beam_in");
            signal_out = addOutPort<bool>("signal_out");
            acquireLockTime = 2.0;
            releaseLockTime = 1.0;
            state.sigma = std::numeric_limits<double>::infinity();
        }

        //acquire_lock->tx_rx, release_lock-> passive
        void internalTransition(OduState& state) const override {
            if (state.phase == ODU_ACQUIRE_LOCK)
                state.phase = ODU_TX_RX;
            else if (state.phase == ODU_RELEASE_LOCK)
                state.phase = ODU_PASSIVE;
            state.sigma = std::numeric_limits<double>::infinity();
        }

        //passive + beam ON -> acquire_lock, tx_rx + beam OFF -> release_lock
        void externalTransition(OduState& state, double e) const override {
            state.sigma = state.sigma - e;
            for (const auto x : beam_in->getBag()) {
                bool beamOn = (x == 0);
                if (state.phase == ODU_PASSIVE && beamOn) {
                    state.phase = ODU_ACQUIRE_LOCK;
                    state.sigma = acquireLockTime;
                } else if (state.phase == ODU_TX_RX && !beamOn) {
                    state.phase = ODU_RELEASE_LOCK;
                    state.sigma = releaseLockTime;
                }
            }
        }

        void output(const OduState& state) const override {
            if (state.phase == ODU_ACQUIRE_LOCK)
                signal_out->addMessage(true);
            else
                signal_out->addMessage(false);
        }

        [[nodiscard]] double timeAdvance(const OduState& state) const override {
            return state.sigma;
        }
    };
}

#endif // __ODU_HPP__
