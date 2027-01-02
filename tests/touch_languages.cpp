#include "../firmware/touch/src/PanelText.hpp"
#include "../firmware/touch/src/LanguageFont.hpp"
#include "../firmware/touch/src/Layout.hpp"
#include <cassert>
#include <cstdio>

int main() {
    using namespace PanelText;
    static uint16_t pixels[240*240];
    assert(!validLanguage(-1) && !validLanguage(count) && count==14);
    assert(!strcmp(lookup("SET",count),"SET"));
    for(unsigned id=0;id<count;++id) {
        assert(validLanguage(id));
        assert(LanguageFont::width(names[id],id,false)>0);
        for(const auto &row:phrases) {
            assert(row[id] && !strcmp(lookup(row[0],id),row[id]));
            assert(LanguageFont::width(row[id],id,false)>0);
            assert(LanguageFont::width(row[id],id,true)>0);
        }
        auto key=[&](int x,int y,const char *word,int width,Layout::Region region) {
            memset(pixels,0,sizeof pixels);
            auto text=lookup(word,id);
            assert(LanguageFont::draw(pixels,x,y,text,id,false,width,0xf800));
            for(int i=0;i<240*240;i++) if(pixels[i] && Layout::region(i%240,i/240,true)!=region) {
                fprintf(stderr,"%s outside at %d,%d\n",text,i%240,i/240);
                return false;
            }
            return true;
        };
        if(id==0) continue; // The English controls use PanelFont.
        assert(key(87,33,"START",51,Layout::TrackingKey));
        assert(key(87,33,"STOP",51,Layout::TrackingKey));
        assert(key(151,26,"PARK",52,Layout::ParkKey));
        assert(key(120,120,"STOP",48,Layout::Center));
        assert(key(89,200,"SET",52,Layout::SetKey));
        assert(key(151,200,"GO",52,Layout::GoKey));
        assert(key(89,216,"HOME",52,Layout::SetKey));
        assert(key(151,216,"HOME",52,Layout::GoKey));
    }
}
