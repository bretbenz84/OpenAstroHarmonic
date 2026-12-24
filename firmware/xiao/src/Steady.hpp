#pragma once
// Magnitudes are in hundredths of a degree. Filter only the printed number.
struct Steady {
    float samples[5]={};
    int count=0, index=0, shown=-1;
    void reset() { count=index=0; shown=-1; }
    int add(float sample) {
        samples[index]=sample;
        index=(index+1)%5;
        if(count<5) ++count;
        float sum=0;
        for(int i=0;i<count;i++) sum+=samples[i];
        float mean=sum/count;
        // Change a tenth at +/-0.07 degrees, 0.02 past the rounding boundary.
        if(shown<0 || mean>=shown*10+7 || mean<=shown*10-7)
            shown=int(mean/10.f+0.5f);
        return shown;
    }
};
