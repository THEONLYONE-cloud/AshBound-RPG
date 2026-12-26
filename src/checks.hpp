static int checks(const Art& art,RenderTexture2D& canvas){
    Storage store{fs::temp_directory_path() / ("AshboundCheck-"+std::to_string(GetRandomValue(100000,999999)))};
    if (!fs::create_directory(store.folder)) return 10;
    Game g(store);
    auto snapshot=[&](const char* name) {
        render(art,g,canvas);
        Image img=LoadImageFromTexture(canvas.texture);
        ImageFlipVertical(&img);
        ExportImage(img,name);
        UnloadImage(img);
    };
    auto click=[&](float x, float y) { Input i; i.cursor={x,y}; i.click=true; g.step(i,.016f); };
    auto key=[&](bool Input::*field){ Input i; i.*field=true; g.step(i,.016f); };
    auto move=[&](int n){ Input i; i.nav=n; g.step(i,.016f); };
    auto confirm=[&]{key(&Input::enter);};
    auto back=[&]{key(&Input::back);};
#define REQUIRE(expr) if(!(expr)){ std::cerr<<"hero "<<g.hero.x<<" y "<<g.hero.feet()<<" room "<<g.hero.room<<" FAIL line "<<__LINE__<<" "<<#expr<<"\n";return 5;}
    REQUIRE(g.selected==1 && g.save.state==FileState::Empty);
    {
        REQUIRE(writeSafely(store.saveFile(),"{\"version\":1,\"checkpoint\":\"courtyard_gate\",\"x\":301}\n"));
        REQUIRE(store.readCheckpoint().x==301);
        auto old=store.folder/"traversal-v3.json";
        REQUIRE(writeSafely(old,Storage::encode({FileState::Valid,280},false)));
        REQUIRE(store.readCheckpoint().x==280);
        Checkpoint early{FileState::Valid,280};
        early.firstDown=early.chronobell=true;
        REQUIRE(store.saveWorld(early));
        Game resumed(store);
        resumed.enterWorld(true);
        REQUIRE(resumed.bell && resumed.fight.second && !resumed.fight.cleared());
        advanceFrame(resumed,{},Tick,false);
        REQUIRE(resumed.screen==Screen::Pause);
        Storage blocked{store.worldFile()};
        REQUIRE(!blocked.saveWorld(early) && store.readCheckpoint().chronobell);
        fs::remove(store.worldFile());
        fs::remove(old);
        fs::remove(store.saveFile());
    }
    int signalBytes=0;
    auto signalData=resource(109,&signalBytes);
    REQUIRE(signalData && signalBytes>0);
    Wave signal=LoadWaveFromMemory(".wav",signalData,signalBytes);
    REQUIRE(IsWaveValid(signal) && signal.frameCount==16*signal.sampleRate);
    UnloadWave(signal);
    int bytes=0;
    auto data=resource(111,&bytes);
    REQUIRE(data && bytes>44);
    Wave theme=LoadWaveFromMemory(".wav",data,bytes);
    REQUIRE(IsWaveValid(theme) && theme.frameCount==48*theme.sampleRate);
    UnloadWave(theme);
    for(int i=0;i<Count;++i){
        auto pcm=Effects::samples(i);
        REQUIRE(*std::max_element(pcm.begin(),pcm.end())>500);
    }
    {
        Game crowd=g;
        crowd.enterWorld(false,true);
        crowd.hero.x=1810;crowd.keeper.active=true;crowd.keeper.time=125;
        crowd.cameraX=2010;crowd.arenaView=1;
        auto& f=crowd.fight;
        f.shield=180;f.mend=75;f.releaseRing=38;f.spark=22;f.sparkX=1900;
        f.zap({1840,350},{2020,310});f.zap({2020,310},{2130,360});
        f.sounds=(1u<<Count)-1;
        Effects mix;mix.sync(crowd);
        if(IsAudioDeviceReady()){
            REQUIRE(mix.playing);
            int count=0;
            for(auto s:mix.sound)count+=IsSoundPlaying(s);
            REQUIRE(count<=5);
            crowd.muted=true;mix.sync(crowd);
            REQUIRE(mix.suspended);
            for(auto s:mix.sound)REQUIRE(!IsSoundPlaying(s));
            crowd.muted=false;mix.sync(crowd);
            REQUIRE(!mix.suspended);
            crowd.keeper.active=false;mix.sync(crowd);
            REQUIRE(!mix.playing);
            crowd.keeper.active=true;
        }
        render(art,crowd,canvas);
        Image sample=LoadImageFromTexture(canvas.texture);
        ImageFlipVertical(&sample);ExportImage(sample,"keeper-effects.png");UnloadImage(sample);
    }
    if(IsAudioDeviceReady())CloseAudioDevice();
    Game arsenal=g;
    key(&Input::boss);
    Input pick;pick.weapon=2;
    g.step(pick,Tick);
    REQUIRE(g.practice && g.fight.hammer && !g.record());
    g.hero.facing=-1;
    snapshot("hammer-left.png");
    Input blow;blow.strike=true;blow.move=1;
    g.step(blow,Tick);
    pick.weapon=1;
    for(int i=0;i<45;i++)g.step(pick,Tick);
    REQUIRE(g.fight.hammer && g.fight.inArc());
    snapshot("hammer-impact.png");
    {
        Game stress=g;
        stress.fight.shards=19;stress.fight.releaseRing=32;stress.fight.mend=58;
        stress.fight.cue(Impact);stress.muted=true;
        Effects fx;fx.sync(stress);
        REQUIRE(!stress.fight.sounds && !fx.playing);
        resizeCanvas(canvas,Viewport(1920,1080).scale);
        REQUIRE(canvas.texture.width==1920 && canvas.texture.height==1080);
        stress.options.reduced=true;
        render(art,stress,canvas);
        Image img=LoadImageFromTexture(canvas.texture);
        ImageFlipVertical(&img);ExportImage(img,"reduced1080.png");UnloadImage(img);
        resizeCanvas(canvas,Viewport(800,450).scale);
        REQUIRE(canvas.texture.width==W);
    }
    for(int i=0;i<40;i++)g.step({},Tick);
    g.step(pick,Tick);REQUIRE(!g.fight.hammer);
    pick.weapon=2;g.step(pick,Tick);
    key(&Input::boss);
    REQUIRE(g.fight.hammer && g.practice);
    g.hero.x=1910;
    g.keeper.active=true;g.keeper.time=Keeper::Attack;
    g.step(blow,Tick);
    for(int i=0;i<100;i++)g.step({},Tick);
    REQUIRE(g.keeper.hp==Keeper::Max-1 && !g.fight.attack);
    pick.weapon=1;
    g=arsenal;
    Game rehearsal=g;
    rehearsal.enterWorld(false,true);
    rehearsal.hero.hasCore=true;
    rehearsal.spawn(Gallery,1470,451);
    rehearsal.interact();
    for(int i=0;i<17*60;i++)rehearsal.step({},1.f/60);
    REQUIRE(rehearsal.screen==Screen::Finale && store.readCheckpoint().state==FileState::Empty);
    confirm();
    REQUIRE(g.screen==Screen::Intro);
    auto video=std::getenv("RECORD_INTRO")?std::fopen("opening.rgba","wb"):nullptr;
    for(int i=0;i<840;i++) {
        REQUIRE(g.screen==Screen::Intro);
        if(video){
            render(art,g,canvas);
            auto frame=LoadImageFromTexture(canvas.texture);
            REQUIRE(frame.data);
            REQUIRE(std::fwrite(frame.data,4,W*H,video)==W*H);
            UnloadImage(frame);
        }
        g.step({},1.f/30);
    }
    if(video) std::fclose(video);
    if(g.screen==Screen::Intro) g.step({},.001f);
    REQUIRE(g.screen==Screen::Play && g.objectiveTime>6 && g.hero.x==280);
    key(&Input::letter);
    REQUIRE(g.screen==Screen::Map && g.mapRow==1);
    move(-1); REQUIRE(g.mapRow==0);
    Input inspect;inspect.click=true;inspect.cursor={300,510};
    g.step(inspect,Tick);REQUIRE(g.mapRow==2);
    key(&Input::read);
    REQUIRE(g.screen==Screen::Letter);back();
    back();back();move(-1);confirm();
    REQUIRE(g.screen==Screen::Title);
    confirm();
    REQUIRE(g.screen==Screen::Play);
    back();move(-1);confirm();
    fs::remove(store.worldFile());
    g=Game(store);
    confirm();
    for(int i=0;i<5;i++) confirm();
    REQUIRE(g.screen==Screen::Play && !g.hero.hasCore);
    fs::remove(store.worldFile());
    g=Game(store);
    auto skip=[&]{
        REQUIRE(g.screen==Screen::Intro);
        Input action;action.skip=true;
        for(int i=0;i<15;i++) g.step(action,.05f);
        REQUIRE(g.screen==Screen::Play && g.objectiveTime>6);
        return 0;
    };
    g.step({},.06f);
    for(int i=0;i<120;i++) g.step({},1.f/60);
    snapshot("menu-shot.png");
    click(180,340);
    REQUIRE(g.screen==Screen::Title);
    move(-1);
    REQUIRE(g.selected==3);
    move(1);
    REQUIRE(g.selected==1);
    move(1);
    confirm();
    REQUIRE(g.screen==Screen::Settings);
    snapshot("settings.png");
    confirm();move(1);confirm();
    REQUIRE(store.readSettings().reduced && store.readSettings().fullscreen);
    back();move(-1);confirm();
    REQUIRE(skip()==0);
    REQUIRE(g.screen==Screen::Play && !g.hero.hasCore);
    Input walk;walk.move=1;
    for(int i=0;i<80;i++)g.step(walk,1.f/60);
    int x=g.safeX;
    REQUIRE(x>600);
    snapshot("world.png");
    key(&Input::jump);
    REQUIRE(g.hero.height>0);
    g.hero.update(0,false,true,true);
    REQUIRE(!g.hero.dashTicks);
    back();
    snapshot("pause.png");
    float frozen=g.hero.height;
    g.step(walk,.08f);
    REQUIRE(g.hero.height==frozen && g.screen==Screen::Pause);
    move(1);confirm();back();
    REQUIRE(g.screen==Screen::Pause);
    move(1);confirm();
    REQUIRE(g.screen==Screen::Title && store.readCheckpoint().x==x);
    snapshot("continue.png");
    move(1);confirm();
    REQUIRE(g.screen==Screen::Replace && g.selected==0);
    snapshot("replace.png");
    confirm();
    REQUIRE(store.readCheckpoint().x==x);
    for(int k=0;k<2;k++){
        g=Game(store);
        REQUIRE(g.selected==0 && g.options.fullscreen && g.options.reduced);
        confirm();
        REQUIRE(g.hero.x==x);
        back();confirm();back();move(-1);confirm();
        REQUIRE(g.screen==Screen::Title);
        click(165,395);click(165,437);
        REQUIRE(skip()==0);
        REQUIRE(g.screen==Screen::Play && store.readCheckpoint().x==280);
        for(int i=0;i<80;i++) g.step(walk,1.f/60);
        click(1210,45);
        REQUIRE(g.screen==Screen::Pause);
        click(171,380);
        REQUIRE(g.screen==Screen::Settings);
        click(170,330);click(146,436);
        REQUIRE(g.screen==Screen::Title && g.save.x==x);
    }
    for(auto view : {Viewport(1920,1080),Viewport(800,600),Viewport(2048,900)}) {
        REQUIRE(g.hit(view.local({view.x+185*view.scale,view.y+395*view.scale}))==1);
        REQUIRE(g.hit(view.local({0,0}))==-1);
    }
    Checkpoint lampSave;
    for(int hz:{30,60,144}){
        fs::remove(store.worldFile());
        g=Game(store);
        confirm();
        REQUIRE(skip()==0);
        g.options.reduced=false;
        int frameNo=0;
        auto film=hz==30 && std::getenv("RECORD_FIGHT")?std::fopen("fight.rgba","wb"):nullptr;
        std::vector<int> mix;
        auto play=[&](Input action){
            g.step(action,1.f/hz);
            if(film){
                render(art,g,canvas);
                Image frame=LoadImageFromTexture(canvas.texture);
                std::fwrite(frame.data,4,W*H,film);
                UnloadImage(frame);
                int start=frameNo*Effects::rate/hz;
                mix.resize(start+Effects::rate/2);
                for(int i=0;i<Count;i++)if(g.fight.sounds&(1u<<i)){
                    auto pcm=Effects::samples(i);
                    for(int j=0;j<int(pcm.size());j++)mix[start+j]+=pcm[j];
                }
            }
            g.fight.sounds=0;
            ++frameNo;
        };
        for(int i=0;i<hz;i++)play({});
        while(g.hero.x<383)play(walk);
        for(int i=0;i<3*hz && g.fight.bug.action!=Action::Charging;i++)play({});
        REQUIRE(g.fight.bug.action==Action::Charging);
        Input guard;guard.guard=true;
        while(g.fight.bug.x-g.hero.x>96)play({});
        for(int i=0;i<hz/3 && !g.fight.counter;i++)play(guard);
        REQUIRE(g.fight.counter && g.fight.life==MaxLife && g.fight.energy==20);
        if(hz==30)snapshot("counter.png");
        for(int i=0;i<hz/4;i++)play({});
        Input strike;strike.strike=true;
        play(strike);
        for(int i=0;i<hz/2;i++){
            play({});
            if(hz==30 && i==6)snapshot("swing.png");
        }
        REQUIRE(g.fight.bug.hp==Armor-2 && !g.fight.bug.riposte);
        bool checkedWave=false;
        for(int i=0;i<hz*14 && !g.fight.cleared();i++){
            Input next;
            if(g.fight.second && g.fight.arrival){
                if(!checkedWave){
                    Game resumed(store);
                    resumed.enterWorld(true);
                    REQUIRE(resumed.fight.second && resumed.fight.bug.hp==Armor && !resumed.fight.cleared());
                    checkedWave=true;
                }
                play({});continue;
            }
            next.strike=!g.fight.attack && std::abs(g.fight.bug.x-g.hero.x)<78;
            if(g.fight.bug.x>g.hero.x+70 && g.hero.x<710)next.move=1;
            if(g.fight.bug.x<g.hero.x)next.move=-1;
            play(next);
        }
        REQUIRE(checkedWave && g.fight.second && g.fight.cleared() && g.fight.life>0);
        for(int i=0;i<hz/2;i++)play({});
        while(g.hero.x<790)play(walk);
        for(int i=0;i<hz/3;i++)play({});
        Input interact;interact.interact=true;play(interact);
        REQUIRE(g.fight.lamp && g.fight.life==MaxLife);
        for(int i=0;i<2*hz;i++)play({});
        if(film){
            std::fclose(film);
            auto raw=std::fopen("fight.pcm","wb");
            REQUIRE(raw);
            for(int v:mix){short sample=short(std::clamp(v,-32000,32000));std::fwrite(&sample,2,1,raw);}
            std::fclose(raw);
        }
        g=Game(store);confirm();
        REQUIRE(g.hero.x==LampX && g.fight.lamp && g.fight.cleared());
        lampSave=store.readCheckpoint();
        std::cout<<"Combat and lamp restart OK "<<hz<<" hz\n";
    }
    for(bool lit:{false,true}){
        g.enterWorld(false);
        g.fight.lamp=lit;
        g.hero.x=430;
        for(int i=0;i<3000 && !g.fight.fallen;i++)g.step({},Tick);
        REQUIRE(g.fight.fallen);
        for(int i=0;i<180 && g.fight.fallen;i++)g.step({},Tick);
        REQUIRE(g.hero.x==(lit?LampX:GateX) && g.fight.life==MaxLife);
    }
    for(bool guard:{false,true}){
        g.enterWorld(false);
        g.hero.x=420;
        for(int i=0;i<200;i++){
            Input action;
            action.guard=guard;
            action.jump=!guard && i==93;
            action.held=true;
            g.step(action,Tick);
        }
        REQUIRE(g.fight.life==MaxLife && !g.fight.counter);
    }
    // Restore the real checkpoint from the combat playthrough for all route runs.
    REQUIRE(lampSave.lit && lampSave.cleared);
    REQUIRE(store.saveWorld(lampSave));
    g=Game(store);
    key(&Input::boss);
    REQUIRE(g.practice && !g.writable && g.hero.room==Pump && !g.hero.hasCore);
    g.fight.fallen=153;g.tick({});
    REQUIRE(g.hero.room==Pump && g.fight.life==MaxLife);
    g.leaveWorld();
    click(160,615);
    REQUIRE(g.practice && g.hero.room==Pump);
    g.leaveWorld();confirm();
    REQUIRE(!g.practice && g.hero.room==Court && g.hero.x==LampX);
    auto equipped=lampSave;equipped.weapons=2;
    REQUIRE(store.saveWorld(equipped));
    g=Game(store);confirm();
    REQUIRE(g.fight.hammer && g.ownsHammer);
    g.step(pick,Tick);
    REQUIRE(!g.fight.hammer && store.readCheckpoint().weapons==1);
    REQUIRE(store.saveWorld(lampSave));
    g=Game(store);confirm();pick.weapon=2;g.step(pick,Tick);
    REQUIRE(!g.fight.hammer && !g.ownsHammer);
    g.fight.pipes=9;
    REQUIRE(g.workshop(Court));
    g.fight.pipes=0;g.toastTime=0;
    g.spawn(Stairs,295,379);
    REQUIRE(g.atBench());
    snapshot("workshop.png");
    key(&Input::interact);
    REQUIRE(g.fight.hammer && store.readCheckpoint().weapons==2 && !g.atBench());
    g=Game(store);confirm();
    REQUIRE(g.ownsHammer && g.fight.hammer);
    g.hero.place(Stairs,560,451);
    Input cast;cast.cast=true;
    g.tick({});
    g.step(cast,Tick);
    for(int n=0;n<40;n++)g.tick({});
    REQUIRE(g.fight.flying && g.fight.worker.hp==Armor && g.fight.bolt.x==g.hero.x+49);
    for(int n=0;n<24 && g.fight.flying;n++)g.tick({});
    REQUIRE(g.fight.worker.hp==Armor-2 && g.fight.spirit==1 && g.fight.arcs==2 && g.fight.energy==10);
    snapshot("chain.png");
    for(int n=0;n<45;n++)g.tick({});
    int wait=g.fight.lightning;
    g.step(cast,Tick);
    REQUIRE(!g.fight.attack && g.fight.lightning<wait);
    wait=g.fight.lightning;
    g.equip(1);g.equip(2);
    REQUIRE(wait>0 && g.fight.lightning==wait && g.fight.hammer);
    Combat single;single.hammer=true;
    Runner runner;runner.place(Court,510,523);
    for(int i=0;i<64;i++){
        single.update(runner,0,false,false,false,false,false,i==0);
        single.chain(runner);
    }
    REQUIRE(single.bug.hp==Armor-2 && single.arcs==1);
    Combat ranged;ranged.hammer=true;
    Runner far;far.place(Court,40,523);
    for(int i=0;i<100;i++){
        ranged.update(far,0,false,false,false,false,false,i==0);
        ranged.chain(far);
        if(i==60)REQUIRE(ranged.flying && ranged.bug.hp==Armor);
    }
    REQUIRE(ranged.bug.hp==Armor-2);
    for(bool exposed:{false,true}){
        Game duel=g;duel.enterWorld(false,true);
        duel.fight.hammer=true;duel.hero.x=1480;
        duel.keeper.active=true;duel.keeper.time=exposed?Keeper::Attack:0;
        duel.step(cast,Tick);
        for(int i=0;i<100;i++){
            duel.tick({});
            if(exposed && i==65){REQUIRE(duel.fight.flying);std::swap(g,duel);snapshot("thunderbolt.png");std::swap(g,duel);}
        }
        REQUIRE(duel.keeper.hp==Keeper::Max-(exposed?2:0));
    }
    Combat blade;
    for(int i=0;i<39;i++)blade.update(runner,0,false,false,false,false,false,i==0);
    REQUIRE(blade.bug.hp==Armor-2 && blade.ember>0);
    REQUIRE(store.saveWorld(lampSave));
    g=Game(store);confirm();
    REQUIRE(!g.bell && g.bellVisible());
    g.hero.x=Game::BellX;key(&Input::interact);
    REQUIRE(g.discovery && g.bell && store.readCheckpoint().chronobell);
    snapshot("discovery.png");
    key(&Input::interact);REQUIRE(!g.discovery);
    g=Game(store);confirm();REQUIRE(g.bell && !g.bellVisible());
    for(int rate:{30,60,144}){
        g.enterWorld(false,true);
        g.hero.x=1610;g.keeper.active=true;g.keeper.time=188;
        Input stop;stop.stopTime=true;
        g.step(stop,1.f/rate);
        int held=g.fight.stopped;
        back();g.step({},.05f);back();
        REQUIRE(g.fight.stopped==held);
        for(int n=1;n<rate*5;n++){
            Input a;a.move=n<rate/2?1:0;
            g.step(a,1.f/rate);
            if(rate==60 && n==120)snapshot("stopped.png");
        }
        REQUIRE(g.hero.x>1680 && g.keeper.time==188 && g.fight.stopped<=1 && g.fight.life==MaxLife);
        g.step(stop,.04f);
        REQUIRE(!g.fight.stopped && g.keeper.time>188 && g.recharge>0);
    }
    g.enterWorld(false,true);
    g.spawn(Court,510,523);g.fight.bug=Crawler{530};g.fight.bug.start(Action::Charging,60);
    g.fight.stopped=50;
    for(int i=0;i<50;i++)g.tick({});
    REQUIRE(g.fight.life==MaxLife && g.fight.bug.x==530 && g.fight.bug.remaining==60);
    g.tick({});REQUIRE(g.fight.life==MaxLife-1);
    g.enterWorld(false,true);
    g.spawn(Stairs,540,451);g.fight.pipes=0;g.fight.cycle=110;g.fight.vent=540;g.fight.stopped=40;
    for(int i=0;i<40;i++)g.tick({});
    REQUIRE(g.fight.cycle==110 && g.fight.life==MaxLife);
    g.tick({});REQUIRE(g.fight.life==MaxLife-1);
    for(bool exposed:{false,true}){
        g.enterWorld(false,true);g.hero.x=1910;g.keeper.active=true;
        g.keeper.time=exposed?Keeper::Attack+10:100;
        g.fight.stopped=600;
        for(int i=0;i<600;i++){g.strikeQueued=!g.fight.attack;g.tick({});}
        REQUIRE(g.keeper.hp==Keeper::Max-int(exposed));
    }
    REQUIRE(store.saveWorld(lampSave));
    for(int hz:{30,60,144}){
        g.enterWorld(false,true);
        auto& f=g.fight;
        REQUIRE(f.takeHit() && f.life==4 && f.shield==720 && f.rearm==2400);
        REQUIRE(!f.takeHit() && f.shield==720);
        for(int i=0;i<hz;i++)g.step({},1.f/hz);
        REQUIRE(!f.takeHit() && !f.shield && f.life==4);
        for(int i=0;i<hz;i++)g.step({},1.f/hz);
        REQUIRE(f.takeHit() && !f.shield && f.life==3);
        for(int i=0;i<hz;i++)g.step({},1.f/hz);
        Input heal;heal.heal=true;f.energy=49;
        g.step(heal,.02f);REQUIRE(f.energy==49 && f.life==3);
        f.earn();g.step(heal,.02f);REQUIRE(f.energy==9 && f.life==5);
        f.energy=100;g.step(heal,.02f);REQUIRE(f.energy==100 && f.life==5);
        g.spawn(Court,600,523);
        Input dodge;dodge.dodge=true;dodge.move=1;
        g.step(dodge,1.f/hz);
        for(int n=1;n<hz/10;n++)g.step({},1.f/hz);
        REQUIRE(f.step && !f.takeHit() && f.life==5);
        if(hz==60)snapshot("phantom.png");
        for(int n=0;n<hz/3;n++)g.step({},1.f/hz);
        REQUIRE(!f.step && g.hero.x==717 && g.hero.grounded);
        g.step(dodge,.02f);REQUIRE(!f.step && f.stepWait>0);
        g.spawn(Gallery,805,451);f.stepWait=0;
        g.step(dodge,.02f);
        for(int i=0;i<hz/3;i++)g.step({},1.f/hz);
        REQUIRE(g.hero.grounded && g.hero.x<GapLeft+Radius);
        f.life=1;f.immune=0;f.rearm=0;
        REQUIRE(f.takeHit() && f.fallen && !f.shield);
        g.step(heal,.02f);REQUIRE(f.life==0);
    }
    g.enterWorld(false,true);
    g.hero.x=1910;g.keeper.active=true;g.keeper.time=Keeper::Attack+12;
    g.fight.takeHit();
    for(int n=0;n<39;n++)g.tick({});
    g.fight.energy=100;g.healQueued=true;g.tick({});
    REQUIRE(g.fight.life==5 && g.fight.energy==50 && !g.keeper.struck);
    snapshot("mend.png");
    g.recharge=1400;g.fight.stopped=100;g.fight.ember=410;
    g.fight.lightning=700;g.fight.stepWait=200;
    auto unchanged=[&]{return g.fight.energy==50 && g.recharge==1400 &&
        g.fight.stepWait==200 && g.fight.ember==410 && g.fight.lightning==700;};
    key(&Input::letter);g.step({},.05f);REQUIRE(unchanged() && g.fight.stopped==100);
    back();back();g.step({},.05f);REQUIRE(unchanged());
    move(1);confirm();REQUIRE(g.screen==Screen::Settings);
    snapshot("controls.png");back();back();
    g.spawn(Court,LampX,523);
    REQUIRE(unchanged() && !g.fight.mend && !g.fight.shield && !g.fight.stopped && g.fight.rearm);
    key(&Input::boss);
    REQUIRE(g.practice && !g.fight.energy && !g.recharge && !g.fight.lightning && !g.fight.stepWait);
    g.leaveWorld();confirm();
    REQUIRE(!g.practice && !g.fight.energy && !g.recharge && !g.fight.ember && !g.fight.lightning);
    g.fight.energy=100;g.recharge=999;g.fight.fallen=153;
    g.tick({});
    REQUIRE(!g.recharge && !g.fight.energy && !g.fight.rearm);
    REQUIRE(store.saveWorld(lampSave));
    Checkpoint unsafe=lampSave;
    unsafe.x=-1;
    REQUIRE(!store.saveWorld(unsafe) && store.readCheckpoint().lit);
    {
        Combat test;
        test.restoreSpan(1);
        Runner actor;
        actor.place(Gallery,510,451);
        for(int i=0;i<142;i++)test.update(actor,0,false,false,false,false,false);
        REQUIRE(test.life==MaxLife-1);
        actor.place(Gallery,410,451);
        for(int i=0;i<220;i++)test.update(actor,0,false,false,false,false,false);
        actor.place(Gallery,540,451);
        for(int i=0;i<142;i++)test.update(actor,0,false,false,false,false,false);
        REQUIRE(test.life==MaxLife-1);
    }
    // Repeated special and Chronobell inputs must respect seals and recharge.
    for(bool hammer:{false,true})for(bool exposed:{false,true}){
        g.enterWorld(false,true);g.fight.hammer=hammer;
        g.hero.x=1910;g.keeper.active=true;g.keeper.time=exposed?Keeper::Attack+1:60;
        Input all;all.cast=all.stopTime=all.strike=true;
        for(int i=0;i<300;i++)g.step(all,1.f/60);
        REQUIRE(!g.fight.stopped && g.recharge==3000);
        REQUIRE(g.keeper.hp==Keeper::Max-(exposed?2:0));
        REQUIRE(g.fight.energy==(exposed?10:0));
        std::cout<<"Freeze probe hammer "<<hammer<<" open "<<exposed<<" damage "<<Keeper::Max-g.keeper.hp<<"\n";
    }
    // Every vent leaves a side reachable with a single grounded step.
    for(int phase=1;phase<=3;phase++)for(float x:{1380.f,1445.f,1800.f,1900.f,1940.f}){
        g.enterWorld(false,true);g.hero.x=x;
        auto& k=g.keeper;k.active=k.steam=true;k.hp=Keeper::Seal*(4-phase);k.target=x;k.time=122;
        Input escape;escape.dodge=true;escape.move=x-Keeper::Left<k.width()+35?1:-1;
        g.step(escape,Tick);
        for(int n=0;n<115;n++)g.tick({});
        REQUIRE(g.fight.life==MaxLife && !g.fight.shield && g.hero.grounded);
    }
    // A frozen counter window must not renew the double damage bonus.
    g.enterWorld(false,true);g.spawn(Court,510,523);
    g.fight.hammer=false;g.fight.bug=Crawler{563};g.fight.bug.start(Action::Stunned,80);g.fight.bug.riposte=true;
    g.fight.stopped=130;
    for(int i=0;i<120;i++){g.strikeQueued=i==0 || i==60;g.tick({});}
    REQUIRE(g.fight.bug.hp==1 && !g.fight.bug.riposte);
    for(int i=0;i<100;i++)g.tick({});
    REQUIRE(g.fight.bug.action!=Action::Stunned);
    // End-to-end navigation through ordinary inputs at different render rates.
    for (int hz : {30,60,144}) for(bool pumpFirst : {false,true})
    for(int kit=0;kit<=(hz==60 && pumpFirst?2:0);kit++){
        const char* loadout=kit==0?"blade":kit==1?"hammer":"mixed";
        int hits=0,parries=0,heals=0,frozenDamage=0,retries=0;
        auto sample=[&](Input input){
            const auto& f=g.fight;
            int life=f.life,hp=g.keeper.hp,counter=f.counter,mend=f.mend;
            bool stopped=f.stopped || (input.stopTime && g.bell && !g.recharge);
            bool alive=!f.fallen;
            g.step(input,1.f/hz);
            hits+=life>f.life;
            parries+=f.counter>counter;
            heals+=f.mend>mend;
            if(stopped)frozenDamage+=hp-g.keeper.hp;
            retries+=alive && f.fallen;
        };
        auto report=[&](int stage,float seconds){
            if(hz==60 && pumpFirst)std::cout<<"Balance "<<loadout<<" stage "<<stage<<" seconds "<<seconds
                <<" hits "<<hits<<" parries "<<parries<<" mends "<<heals<<" frozenKeeperDamage "<<frozenDamage<<" deaths "<<retries<<"\n";
            hits=parries=heals=frozenDamage=retries=0;
        };
        REQUIRE(store.saveWorld(lampSave));
        g=Game(store);
        confirm();
        REQUIRE(g.hero.x==LampX && g.fight.lamp && g.fight.cleared());
        Input left;left.move=-1;
        for(int i=0;g.hero.x>300 && i<3*hz;i++)g.step(left,1.f/hz);
        for(int i=0;i<hz/4;i++)g.step({},1.f/hz);
        g.options.reduced=false;
        float dt=1.f/hz;
        auto movie=(hz==30 && !pumpFirst && std::getenv("RECORD_ROUTE"))?std::fopen("route.rgba","wb"):nullptr;
        auto update=[&](int dir,bool jump=false,bool dash=false){
            Input i;i.move=dir;i.held=true;i.jump=jump;i.dash=dash;
            g.step(i,dt);
            if(movie){
                render(art,g,canvas);
                Image frame=LoadImageFromTexture(canvas.texture);
                std::fwrite(frame.data,4,W*H,movie);
                UnloadImage(frame);
            }
        };
        auto run=[&](int x) {
            int dir=x>g.hero.x?1:-1;
            for(int n=0;n<6*hz && (x-g.hero.x)*dir>0;n++) update(dir);
        };
        auto stop=[&]{for(int i=0;i<hz/3;i++)update(0);};
        auto leap=[&](int dir,bool dash=false) {
            update(dir,true);
            for(int i=1;i<hz;i++){
                update(dir,false,dash && i==hz/3);
                if(i>hz/5 && g.hero.grounded)break;
            }
        };
        auto use=[&]{key(&Input::interact);};
        auto climb=[&]{
            run(425);leap(1);
            run(620);leap(1);
            run(825);leap(1);
            run(1030);leap(1);
            run(1375);stop();use();
        };
        auto spanFight=[&]{
            if(g.fight.span()==2)return;
            bool captured=false;
            for(int i=0;i<hz*18 && g.fight.span()<2;i++){
                auto& f=g.fight;
                Input a;
                float dx=(f.sentry.hp?f.sentry.x:575)-g.hero.x;
                a.move=dx<0?-1:1;
                if(f.sentry.hp){
                    a.strike=std::abs(dx)<72 && !f.attack;
                }else if(f.cooling()){
                    a.strike=std::abs(dx)<72 && !f.attack;
                }else{
                    a.move=g.hero.x>440?-1:0;
                    if(hz==60 && !captured && f.cycle>20){snapshot("wisp.png");captured=true;}
                }
                g.step(a,1.f/hz);
            }
        };
        if(!pumpFirst) {
            climb();
            REQUIRE(g.hero.room==Gallery);
            run(290);leap(1);spanFight();
            REQUIRE(g.fight.span()==2 && store.readCheckpoint().span==2);
            run(700);
            REQUIRE(g.gapSeen);
            if(hz==60) snapshot("broken.png");
            run(849);leap(1,true);
            REQUIRE(g.hero.x<GapRight);
            for(int i=0;i<hz && !g.hero.grounded;i++)update(0);
            REQUIRE(g.hero.grounded && g.hero.x<GapLeft);
            for(int attempt=0;attempt<2;attempt++){
                run(845);
                for(int i=0;i<hz;i++)update(0);
                REQUIRE(g.hero.grounded && g.hero.x<GapLeft && g.fight.span()==2);
            }
            run(153);stop();use();
            REQUIRE(g.hero.room==Court);
        }
        run(132);stop();use();
        if(kit){
            run(290);stop();use();
            REQUIRE(g.ownsHammer && g.fight.hammer);
        }
        float startPipes=g.worldTime;
        for(int sector=0;sector<4;sector++){
            REQUIRE(g.hero.room==Stairs+sector);
            if(sector%2){run(285);leap(1);}
            run(485);
            bool shot=false;
            for(int i=0;i<hz*70 && g.fight.sealed(g.hero.room);i++){
                auto& f=g.fight;
                Input a;
                float dx=(f.worker.hp?f.worker.x:f.spiritX())-g.hero.x;
                a.move=dx<0?-1:1;
                if(f.delay)a.move=0;
                else if(f.spirit && f.cycle>0 && f.cycle<142){
                    a.move=f.vent<760?1:-1;
                    if(std::abs(g.hero.x-f.vent)>85)a.move=0;
                    if(hz==60 && !shot && f.cycle>50){snapshot("chamber.png");shot=true;}
                }else if(f.worker.action==Action::Charging && std::abs(dx)<105)a.guard=true;
                else if(f.worker.hp || f.cooling())a.strike=std::abs(dx)<74 && !f.attack;
                if(kit==2)a.weapon=f.worker.hp?1:2;
                sample(a);
                REQUIRE(!(f.worker.action==Action::Charging && f.spirit && f.cycle>=102 && f.cycle<142));
            }
            REQUIRE(g.hero.room==Stairs+sector && g.fight.pipes==2*sector+2);
            REQUIRE(store.readCheckpoint().pipes==g.fight.pipes);
            run(sector==2?1100:1120);leap(1);
            if(sector==2){run(1330);leap(1);}
            run(1520);stop();
            REQUIRE(g.nearby()==1);
            if(hz==60 && sector==3)snapshot("pressure.png");
            for(int i=0;i<hz*42 && g.hero.room==Stairs+sector;i++){
                if(g.aligned())use();else update(0);
            }
        }
        report(3,g.worldTime-startPipes);
        std::cout<<"Route OK stage 3 seconds "<<g.worldTime-startPipes<<"\n";
        REQUIRE(g.hero.room==Pump && g.shortcut());
        Game retry=g;
        retry.fight.fallen=153;
        retry.tick({});
        REQUIRE(retry.shortcut() && retry.hero.room==Court && retry.hero.x==LampX);
        g=Game(store);confirm();
        REQUIRE(g.shortcut() && g.hero.room==Pump);
        run(1310);stop();use();
        REQUIRE(g.hero.room==Court && g.hero.x==LampX);
        use();REQUIRE(g.hero.room==Pump && g.hero.x==1350);
        run(1540);
        REQUIRE(g.keeper.active && !g.hero.hasCore);
        auto duel=[&](int mode){
            auto& k=g.keeper;
            bool shot=false, plume=false;
            float farthest=0;
            for(int i=0;i<hz*310 && k.hp && !g.fight.fallen;i++){
                Input a;
                float x=g.hero.x;
                farthest=std::max(farthest,x);
                if(!mode && hz==60 && k.move==3 && k.time==140)snapshot("wide.png");
                if(k.open()){
                    a.move=1;
                    a.strike=!k.struck && x>k.center-Keeper::Reach+4 && !g.fight.attack;
                }else if(k.steam){
                    if(k.time<235 && std::abs(x-k.target)<k.width()+28)a.move=k.target>Keeper::Left+150?-1:1;
                    if(!plume && hz==60 && k.time>177 && !mode){snapshot("keeper-vent.png");plume=true;}
                }else if(!k.resolved){
                    float until=(k.wave()-x-19)/4.3f;
                    if(mode || k.move%2){
                        a.jump=until<35 && until>20 && g.hero.grounded;
                        a.held=true;
                    }else a.guard=until<17;
                    if(!shot && hz==60 && k.time>116 && !mode){snapshot("keeper.png");shot=true;}
                }
                if(mode==2 && k.move==12 && k.time<2)snapshot("memory.png");
                if(!mode && kit==2)a.weapon=k.move%2?1:2;
                if(mode)g.step(a,1.f/hz);else sample(a);
            }
            if(!mode)report(4,k.ticks/120.f);
            if(!mode)std::cout<<"Arena reach "<<farthest<<"\n";
            std::cout<<"Keeper "<<mode<<" rate "<<k.odds<<" vents "<<k.vents<<"/"<<k.decisions<<" hits "<<k.hits<<" seconds "<<k.ticks/120.f<<" hp "<<k.hp<<"\n";
        };
        if(hz==60 && pumpFirst && !kit){
            Game saved=g;
            for(int mode:{1,2}){
                g=saved;g.writable=false;
                auto& k=g.keeper;
                k.mode=mode;
                for(int i=0;i<6;i++)k.observe(true);
                k.retry();
                duel(mode);
                REQUIRE(!k.hp && k.odds==(mode==1?30:55));
                for(int i=0;i<8;i++)k.observe(false);
                k.attempt();REQUIRE(k.odds==30);
            }
            g=saved;
            for(int i=0;i<60*50 && g.hero.room==Pump;i++)g.step({},dt);
            REQUIRE(g.hero.room==Court && !g.hero.hasCore && g.shortcut());
            use();run(1540);
        }
        duel(0);
        REQUIRE(!g.keeper.hp && !g.hero.hasCore && !g.fight.fallen);
        g=Game(store);confirm();
        REQUIRE(!g.keeper.hp && !g.hero.hasCore);
        run(2000);stop();use();
        REQUIRE(g.keeper.light>0);
        use();REQUIRE(!g.keeper.hp && g.hero.hasCore);
        REQUIRE(g.hero.hasCore);
        if(hz==60)snapshot("charged.png");
        g=Game(store);confirm();
        REQUIRE(g.hero.room==Pump && g.hero.hasCore);
        {
            Game practice=g;
            practice.writable=false;
            Input jump; jump.jump=jump.held=true;
            practice.step(jump,1.f/hz);
            Input dash;dash.dash=dash.held=true;dash.move=-1;
            practice.step(dash,1.f/hz);
            REQUIRE(practice.hero.dashTicks>0);
        }
        run(1010);leap(-1);
        run(566);leap(-1);
        run(154);stop();use();
        REQUIRE(g.hero.room==Court);
        climb();
        REQUIRE(g.hero.room==Gallery);
        run(285);leap(1);spanFight();
        REQUIRE(g.fight.span()==2);
        run(740);
        key(&Input::letter);
        REQUIRE(g.screen==Screen::Map);
        if(hz==60) snapshot("route-map.png");
        back();
        run(798);leap(1,true);
        REQUIRE(g.hero.grounded && g.hero.x>=GapRight);
        run(1490);stop();use();
        REQUIRE(g.screen==Screen::Lift && !store.readCheckpoint().lift);
        for(int i=0;i<17*hz;i++){
            g.step({},dt);
            if(i==12*hz && hz==60)snapshot("lift.png");
        }
        REQUIRE(g.screen==Screen::Finale && g.completed && store.readCheckpoint().lift);
        if(hz==60)snapshot("chapter.png");
        confirm();REQUIRE(g.screen==Screen::Lift);
        for(int i=0;i<17*hz;i++)g.step({},dt);
        click(770,573);REQUIRE(g.screen==Screen::Title);
        g=Game(store);confirm();
        REQUIRE(g.completed && g.hero.room==Gallery && g.nearby()==1);
        if(movie){std::fclose(movie);movie=nullptr;}
        run(1140);leap(-1,true);
        REQUIRE(g.hero.grounded && g.hero.x<GapLeft);
        std::cout<<"Route OK "<<hz<<" hz pump first "<<pumpFirst<<"\n";
    }
    for(int late=0;late<=14;late++) {
        Runner test;
        test.place(Gallery,837,451);
        test.vx=300;
        for(int n=0;n<130;n++){
            test.update(1,n==late,false,true);
            REQUIRE(!(test.grounded && test.x>GapLeft+Radius));
        }
    }
    Runner trial;
    trial.place(Pump,1630,387);trial.hasCore=true;
    for(int i=0;i<100;i++)trial.update(0,i==0,false,true);
    REQUIRE(trial.grounded && trial.feet()==practiceStep.y);
    trial.update(-1,true,false,true);
    trial.update(-1,false,true,true);
    for(int i=0;i<26;i++)trial.update(-1,false,true,true);
    REQUIRE(!trial.canDash && !trial.dashTicks);
    for(int i=0;i<120;i++)trial.update(0,false,false,true);
    REQUIRE(trial.grounded && trial.canDash);
    Runner impact;
    impact.place(Pump,558,480);
    impact.hasCore=true;
    impact.update(-1,false,true,true);
    for(int i=0;i<18;i++)impact.update(-1,false,false,true);
    REQUIRE(impact.x>=420+Radius);
    Runner head;
    head.place(Pump,700,509);
    bool touchedCeiling=false;
    for(int i=0;i<60;i++){
        head.update(0,i==0,false,true);
        REQUIRE(head.feet()-Body>=365);
        if(head.feet()-Body==365)touchedCeiling=true;
    }
    REQUIRE(touchedCeiling);
    for(int delay: {4,24,44,62}){
        Runner jump;
        jump.place(Gallery,810,451);
        jump.hasCore=true;
        jump.vx=Speed;
        for(int n=0;n<110;n++) jump.update(1,n==0,n==delay,true);
        REQUIRE(jump.grounded && jump.x>GapRight);
    }
    // A jump can clear the charge, and holding guard past the parry window only blocks.
    REQUIRE(writeSafely(store.worldFile(),"partial save"));
    REQUIRE(store.readCheckpoint().state==FileState::Invalid);
    fs::remove(store.worldFile());
    float reference=0;
    for(int hz:{30,60,144}){
        g.enterWorld(false);
        for(int n=0;n<hz*2;n++){
            Input input;
            input.move=1;
            input.held=true;
            input.jump=(n==hz/2);
            g.step(input,1.f/hz);
        }
        if(hz==30)reference=g.hero.x;
        REQUIRE(reference==g.hero.x && g.hero.grounded);
    }
    REQUIRE(writeSafely(store.worldFile(),"broken"));
    g=Game(store);
    REQUIRE(g.save.state==FileState::Invalid && g.selected==1);
    confirm();REQUIRE(skip()==0);back();move(-1);confirm();
    REQUIRE(g.screen==Screen::Title && store.readCheckpoint().state==FileState::Invalid);
    click(180,511);REQUIRE(g.quit);
    fs::remove(store.worldFile());
    fs::remove(store.settingsFile());
    fs::remove(store.folder);
    std::cout<<"PASS: navigation, state, focus, pause, protection, restart, viewport\n";
    return 0;
}





