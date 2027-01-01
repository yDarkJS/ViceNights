#pragma once
struct Controls {
    static constexpr unsigned up=1, cross=0x1000;
    unsigned prev=0;
    bool connected=false,greet=false,mock=false,call=false,confirm=false,cancel=false;
    void tick(unsigned held,bool ok){
        unsigned edge=connected && ok ? held&~prev : 0;
        prev=held; connected=ok;
        cancel=!ok || (edge&0x2000);
        call=!cancel && (edge&up) && (held==up || held==(up|cross));
        mock=(edge&0x4000)!=0;
        greet=!cancel && (edge&cross) && !(held&~(up|cross));
        confirm=!cancel && (edge&cross) && held==cross;
    }
};
