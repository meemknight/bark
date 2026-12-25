// OP-XY panel adapted from midnight94's Bark 32 artwork.
#include "display.h"
#include "art.hpp"

namespace bark {
using opxy::u32;
using opxy::i32;
using namespace opxy::draw;

inline void display_reset(DisplayState& state) {
    state.header.reset();
    state.model = 6;
    state.age = 1024;
    state.strike = 0;
}

namespace {
/// Keep the original cabinets and black keys. Reuse the white key separators
/// with a different perspective for each piano to stay within the node budget.
inline void cabinet(Frame& frame, u32 model) {
    for (u32 n=art::housing[0]; n<art::cues[0]; ++n) hide(frame,n);
    for (u32 n=art::housing[model]; n<art::housing[model+1]; ++n)
        place(frame,n,0,23*unit,unit,0,Paint::keep);
    for (u32 j=0; j<art::divisions[model]; ++j) {
        const auto& key = art::bed[model][j];
        place(frame,art::separators+j,key.x*16,23*unit+key.y*16,key.scale,0,Paint::keep);
        turn(frame,art::separators+j,{key.cosine,key.sine});
    }
    for (u32 n=art::accidentals[model]; n<art::accidentals[model+1]; ++n)
        place(frame,n,0,23*unit,unit,0,Paint::keep);
}
inline void digits(Frame& frame, u32 n, i32 x, i32 y, u32 amount) {
    const u32 value = ((amount>>8)*100u)>>23;
    const char str[] = {char('0'+value/10), char('0'+value%10), 0};
    text(frame,n,x*unit,y*unit,unit,str);
}
} // namespace

inline void display(DisplayState& state, const opxy::SynthScreenInput& input, Frame& frame) {
    const auto& shift = shift_row(input.track().asInstrument().value());
    const params::Values p{input.slots().data()};
    const u32 edition = (u32(shift.values[4] >> 16)*3) >> 15;
    const u32 model = edition && u32(p.piano())>=4 ? u32(p.piano())-4 : u32(p.piano());
    opxy::ui::ParameterHeader<params::kTable> header(state.header);
    if (edition && !shift.held) {
        if (p.mallet()==params::Mallet::Metal) header.setCaption(params::Id::Mallet,edition==2?"Rubber":"Steel");
        if (model==3) header.setCaption(params::Id::Piano,"CP70");
        if (model==0) header.setCaption(params::Id::Piano,"Rhds");
        if (model==1) header.setCaption(params::Id::Piano,"Wurli");
        header.setCaption(params::Id::Rig,"-");
        header.setCaption(params::Id::Motion,"-");
    }
    header.draw(input,frame,0,shift);
    if (state.model!=model) {
        cabinet(frame,model);
        state.model=model;
    }
    if (input.noteStarted()) {
        state.age=0;
        state.strike=(state.strike+5)%13;
    }
    state.age=clamp(i32(state.age)+clamp(input.elapsed(),0,102),0,1024);
    const u32 held=input.heldNotes() ? input.heldNotes().value() : 0;
    for (u32 n=0; n<3; ++n) {
        const u32 id=art::meters+4+n;
        if (input.reducedMotion() || (n>=held && (n || state.age>160))) {
            hide(frame,id);
            continue;
        }
        const u32 pos=art::divisions[model]/2-8+state.strike+2*n;
        const auto& key=art::bed[model][pos];
        place(frame,id,key.x*16 - (key.scale*key.sine/32),key.y*16 + 18*unit +
              key.scale*key.cosine/32,unit,0,Paint::keep);
    }
    const char* names[] = {"RHODES MK I","WURLI 200A","PIANET T","CP80","RHODES MK V","WURLI 140B"};
    const i32 offsets[] = {56,52,40,23,59,52};
    const char* name=edition && model==3 ? "CP70" : names[model];
    text(frame,24,(240-offsets[model])*unit,62*unit,unit,name);
    text(frame,25,190*unit,207*unit,unit,edition==2?"BARK 10 / midnight94":
         edition==1?"BARK 17 / midnight94":"BARK 32 / midnight94");

    const u32 choices[] = {model,6+u32(p.mallet()),10+u32(p.rig()),13+u32(p.motion())};
    const char* normal[] = {"BARK",edition?"COLOR":"VOICING",edition?"STRIKE":"DRIVE","TREMOLO"};
    const char* shifted[] = {"TOUCH","DECAY","MECH","RATE"};
    const bool secondary=shift.held && !shift.line;
    for (u32 n=art::cues[0]; n<art::meters; ++n) hide(frame,n);
    for (u32 n=0; n<4; ++n) {
        const bool right=n>=2;
        const i32 y=n%2?165:65;
        const u32 value=secondary ? u32(shift.values[n]) : u32(input.slots()[n]);
        const i32 labelX=right ? (n==3 && !secondary ? 413:423) : 12;
        text(frame,16+n,labelX*unit,y*unit,900,secondary?shifted[n]:normal[n]);
        digits(frame,20+n,(right?428:12),y+36,value);
        const u32 cue=choices[n];
        if (!secondary && !(edition && n==2)) {
            for (u32 j=art::cues[cue]; j<art::cues[cue+1]; ++j)
                place(frame,j,(right?408:56)*unit,(y+18)*unit,unit*3/2,0,Paint::keep);
        }
        const i32 x=(right?410:12)*unit + i32((value>>16)*58u/32u);
        place(frame,art::meters+n,x,(y+44)*unit,unit,0,Paint::keep);
    }
}
}
