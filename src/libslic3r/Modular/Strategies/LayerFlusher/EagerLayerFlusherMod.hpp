#pragma once

#include <iostream>
#include <vector>
#include "libslic3r/Modular/ModuleABI.hpp"
#include "libslic3r/Layer.hpp"

namespace Slic3r::Modular {

// Community Plugin: Eager Layer Buffer Flusher
// Returns the unused capacity of the per-layer slice buffers once infill is done.
class EagerLayerFlusherMod : public IOrcaMod {
public:
    EagerLayerFlusherMod() = default;
    virtual ~EagerLayerFlusherMod() = default;

    const char* get_id() const override { return "eager_layer_flusher"; }
    const char* get_name() const override { return "Eager Layer Buffer Flusher"; }
    const char* get_version() const override { return "1.0.0"; }
    const char* get_author() const override { return "Modular RepRap Community"; }
    const char* get_description() const override {
        return "Reclaims the unused capacity of the slice contour buffers after perimeters and infills are generated. Universal for any nozzle size.";
    }

    SubsystemHook get_target_hook() const override {
        return SubsystemHook::ResourceOptimizer;
    }

    bool on_load(ModuleContext &ctx) override {
        m_active = true;
        ctx.log_info("Eager Layer Flusher Active: Rolling memory reclamation enabled.");
        return true;
    }

    void on_unload() override {
        m_active = false;
    }

    bool is_active() const { return m_active; }

    // Never clears the buffers: re-slicing restores the layer from raw_slices, and tool ordering
    // reads them after infill.
    void flush_layer_buffers(Layer *layer) const {
        if (!m_active || !layer) return;

        for (LayerRegion *layerm : layer->regions()) {
            if (!layerm) continue;

            layerm->raw_slices.shrink_to_fit();
            layerm->fill_no_overlap_expolygons.shrink_to_fit();
        }
    }

private:
    bool m_active{true};
};

} // namespace Slic3r::Modular
