// Bark by midnight94. Host regression checks for the modified OP-XY port.
#include "../engine.cpp"
#include <cstdio>
#include <cmath>

using opxy::i32;
using opxy::u32;

static i32 choice(unsigned i, unsigned n) { return i32(2147483647.0*(i+0.5)/n); }

/// Compare the raw double-rate stereo buffer before host gain and downsampling.
/// These cumulative signatures were taken from a separate evaluation of Bark 32
/// at the six model boundaries. Each includes the 24 mallet/rig/mode combinations.
static bool current_bank() {
    const u32 expected[] = {0xb62e7948u,0x7916cb17u,0x4c8cf049u,0xa0208960u,0xd1317901u,0x8aee7a57u};
    u32 hash = 0;
    for (unsigned model=0; model<6; ++model) {
        for (unsigned j=0; j<24; ++j) {
            bark::Voice voice{};
            bark::Shared shared{};
            bark::initialize(voice,shared,1);
            voice.seed = 0x9e3779b9u;
            i32 controls[16] = {15728<<16,16384<<16,0,0,choice(model,6),choice(j/3%4,4),
                                choice(j%3,3),choice(j/12,2),16384<<16,16384<<16,
                                j%4 ? 16384<<16 : 2147483647,11796<<16,0,25886<<16};
            if (j%2) {
                controls[0]=21183<<16; controls[1]=19262<<16; controls[2]=15362<<16;
                controls[3]=14520<<16; controls[8]=9135<<16; controls[9]=21140<<16;
            }
            u32 pitch[64];
            for (auto& inc:pitch) inc=j%3==0 ? 42852281u : j%3==1 ? 12740264u : 171409124u;
            for (unsigned block=0; block<52; ++block) {
                if (block==33) bark::release(voice,shared,1);
                i32 samples[128];
                bark::render(voice,shared,1,samples,controls,pitch);
                for (u32 sample:voice.stereo) hash=(hash*33u)^sample;
                for (auto x:samples) if (x < -1073741824 || x > 1073741824) return false;
            }
        }
        if (hash!=expected[model]) {
            std::printf("Bark 32 reference mismatch on piano %u\n",model);
            return false;
        }
    }
    return true;
}

/// Check the A4 fundamental, stereo routing and note transitions across editions.
static bool audition(unsigned version, unsigned model, unsigned mode) {
    bark::Voice voice{};
    bark::Shared shared{};
    bark::initialize(voice,shared,1);
    bark::start(voice,shared,1);
    i32 controls[16] = {15728<<16,16384<<16,0,24000<<16,choice(model,6),choice(0,4),
                        choice(0,3),choice(mode,2),16384<<16,16384<<16,16384<<16,
                        11796<<16,choice(version,3),25886<<16};
    u32 pitch[64];
    for (auto& inc:pitch) inc=42852281u;
    double s=0,c=0,power=0;
    bool stereo=false;
    for (unsigned b=0;b<345;++b) {
        i32 samples[128];
        bark::render(voice,shared,1,samples,controls,pitch);
        for(unsigned i=0;i<64;i++) {
            double phase = (64*b+i)*6.283185307179586*440/44100.0;
            double x=samples[2*i]/2147483648.0;
            s+=x*std::sin(phase); c+=x*std::cos(phase); power+=x*x;
            stereo |= samples[2*i]!=samples[2*i+1];
        }
    }
    if (power<0.0001 || (s*s+c*c)<0.01*power*345*64 ||
        (!version && stereo!=bool(mode)) || (version && !stereo)) {
        std::printf("Audition failure on bank %u piano %u mode %u stereo %d, power %f\n",
                    version,model,mode,int(stereo),power);
        return false;
    }
    bark::release(voice,shared,1);
    for (unsigned n=0;n<128;++n) {
        i32 samples[128];
        if (n%16==0) bark::start(voice,shared,1);
        for (unsigned k=0;k<14;++k)
            if (k!=4 && k!=12) controls[k]=((n*(2*k+3))&16) ? 0x7fffffff : 0;
        for (unsigned i=0;i<64;++i) pitch[i]=(n&1) ? 1223000000u-i*111111 : 800000u+i*230;
        bark::render(voice,shared,1,samples,controls,pitch);
        for (auto x:samples) if (x < -1073741824 || x > 1073741824) return false;
    }
    bark::destroy(voice,shared,1);
    return true;
}

int main() {
    if (!current_bank()) return 1;
    for(unsigned version=0;version<3;version++)
        for(unsigned model=0;model<(version ? 4u : 6u);model++)
            for(unsigned mode=0;mode<2;mode++)
                if (!audition(version,model,mode)) return 1;
    std::puts("Bark 32 reference, all editions, stereo, tuning, release and control extremes passed.");
}
