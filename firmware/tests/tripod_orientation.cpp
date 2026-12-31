#include <assert.h>
#include <math.h>
#include "../xiao/src/LevelLink.hpp"
#include "../xiao/src/Fixed.hpp"
#include "../xiao/src/Tripod.hpp"
#include "../xiao/src/DialScale.hpp"
int main() {
    const int low[3][2]={{-100,0},{50,87},{50,-87}};
    for(int leg=0;leg<3;leg++) for(int sign=1;sign>=-1;sign-=2) {
        LevelLink::Frame frame;
        frame.set(true,sign*low[leg][0],sign*low[leg][1]);
        assert(frame.intact());
        int p=tripodAxis(frame.pitch()),r=tripodAxis(frame.roll());
        LegCue cue=chooseLeg(p,r,-1);
        assert(cue.leg==leg && cue.correction*sign>0);
        float mag=sqrtf(p*p+r*r), scale=dialRadius(mag)/mag;
        int x=dotX(120,lroundf(p*scale)),y=dotY(120,lroundf(r*scale));
        assert((x-120)*(badgeX[leg]-120)*sign>0);
        assert(leg==0 ? y==120 : (y-120)*(badgeY[leg]-120)*sign>0);
    }
    assert(badgeX[0]<120 && badgeY[0]==120);
    assert(badgeX[1]>120 && badgeY[1]>120);
    assert(badgeX[2]>120 && badgeY[2]<120);
    assert(chooseLeg(0,0,-1).leg==-1);
    assert(dotX(120,0)==120 && dotY(120,0)==120);
}
