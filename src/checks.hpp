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
    {
        Game talk(Storage{});talk.enterWorld(false);
        talk.muted=true;
        talk.updateVoice(.2f,0);
        REQUIRE(talk.voice.current==Dialogue::Market);
        {Game original=g;g=talk;snapshot("arkaeon-caption.png");g=original;}
        talk.open(Screen::Pause);float left=talk.voice.remaining;
        talk.updateVoice(2,0);REQUIRE(talk.voice.remaining==left);
        talk.open(Screen::Play);talk.updateVoice(.01f,1u<<Lock);
        REQUIRE(talk.voice.current<0);
        talk.voice.queue(Dialogue::Market);REQUIRE(talk.voice.pending<0);
        talk.fight.attack=14;talk.voice.queue(Dialogue::Rest,.4f);
        talk.updateVoice(.5f,0);REQUIRE(talk.voice.pending==Dialogue::Rest);
        talk.fight.attack=0;talk.updateVoice(.5f,0);
        REQUIRE(talk.voice.current==Dialogue::Rest);
        talk.open(Screen::Lift);talk.updateVoice(.01f,0);
        REQUIRE(talk.voice.current<0);
        talk.enterWorld(false,true);talk.updateVoice(.1f,1u<<Hurt);
        REQUIRE(talk.voice.current<0 && talk.voice.pending<0);
        talk.enterWorld(false);talk.spawn(Boilers,160,387);
        talk.hero.vx=160;talk.updateVoice(.01f,1u<<Lock);
        talk.updateVoice(.6f,0);
        REQUIRE(talk.voice.current==Dialogue::Coat);
        talk.updateVoice(.1f,1u<<Rush);
        REQUIRE(talk.voice.current<0);
        talk.hero.vx=0;
        talk.updateVoice(1,1u<<Parry);
        REQUIRE(talk.voice.current<0);
        talk.updateVoice(8,1u<<Parry);
        REQUIRE(talk.voice.current==Dialogue::Slow);
        talk.fight.attack=24;
        talk.updateVoice(.1f,0);
        REQUIRE(talk.voice.current==Dialogue::Slow);
        talk.updateVoice(9,1u<<Parry);
        REQUIRE(talk.voice.current==Dialogue::Saw);
        talk.updateVoice(9,1u<<Parry);
        REQUIRE(talk.voice.current<0);
        talk.updateVoice(26,1u<<Parry);
        REQUIRE(talk.voice.current==Dialogue::Slow);
        talk.fight.ferrin=true;talk.updateVoice(.1f,1u<<Break);
        REQUIRE(talk.voice.current<0 && !talk.voice.heard);
        talk.fight.ferrin=false;talk.fight.attack=0;talk.fight.pipes=9;
        talk.completed=true;talk.voice=Dialogue{};
        talk.spawn(Boilers,1410,385);talk.hero.vx=180;
        talk.updateVoice(.6f,0);
        REQUIRE(talk.voice.current==Dialogue::Marks && !talk.voice.heard);
        talk.spawn(Pump,1450,387);talk.voice=Dialogue{};
        talk.keeper.active=true;talk.keeper.time=talk.keeper.opening();
        talk.updateVoice(.02f,1u<<Lock);REQUIRE(talk.voice.current==Dialogue::Glass);
        talk.updateVoice(.02f,1u<<Vent);REQUIRE(talk.voice.current<0);
        Checkpoint marked{FileState::Valid,280};marked.spoken=255;
        REQUIRE(store.saveWorld(marked) && store.readCheckpoint().spoken==255);
        fs::remove(store.worldFile());
    }
    {
        // Fully explored campaign, with Ferrin selected and the Keeper core still on the floor.
        Checkpoint full{FileState::Valid,2010,387,Pump,7,true,false,false,true,true,2,false,9,true,1,true,true,true};
        Checkpoint between=full;
        between.defeated=false;between.gunner=true;between.x=1450;
        REQUIRE(store.saveWorld(between));
        Game next(store);next.enterWorld(true);
        REQUIRE(next.keeper.gunner && next.keeper.hp==Keeper::GunMax && !next.hero.hasCore);
        next.keeper.retry();
        REQUIRE(next.keeper.gunner && next.keeper.hp==Keeper::GunMax);
        next.hero.x=1900;next.keeper.active=true;next.keeper.pattern=Keeper::Burst;
        next.keeper.time=next.keeper.release()-1;
        next.fight.stopped=12;
        next.keeper.update(next.hero,next.fight);
        REQUIRE(next.keeper.time==next.keeper.release()-1);
        next.fight.stopped=0;
        int fired=0;
        for(int i=0;i<50;i++){
            next.fight.sounds=0;
            next.keeper.update(next.hero,next.fight);
            if(next.fight.sounds&(1u<<Gunshot))++fired;
        }
        REQUIRE(fired==3 && next.keeper.resolved && next.fight.life<MaxLife);
        full.discoveries=4095;full.spoken=255;
        REQUIRE(store.saveWorld(full));
        Game restored(store);restored.enterWorld(true);
        REQUIRE(restored.fight.ferrin && restored.fight.reinforced && restored.ownsHammer);
        REQUIRE(restored.brassStock()==6 && restored.steelStock()==1);
        REQUIRE(!restored.keeper.hp && !restored.hero.hasCore && restored.nearby()==1);
        restored.interact();
        REQUIRE(restored.hero.hasCore && restored.voice.heard==255);
        auto after=store.readCheckpoint();
        REQUIRE(after.core && after.discoveries==4095 && after.spoken==255);
        restored.enterWorld(false,true);
        REQUIRE(!restored.record() && Storage::encode(after)==Storage::encode(store.readCheckpoint()));
        fs::remove(store.worldFile());
        REQUIRE(writeSafely(store.settingsFile(),"1 1\n"));
        auto old=store.readSettings();
        REQUIRE(old.fullscreen && old.reduced && old.voice==10 && old.music==10 && old.effects==10);
        fs::remove(store.settingsFile());
    }
    {
        Game title=g;
        IntroAudio music;
        music.sync(title,true);
        if(IsAudioDeviceReady()){
            REQUIRE(music.activeClip()==120 && music.looping());
            title.previous=Screen::Title;title.open(Screen::Settings);
            music.sync(title,false);REQUIRE(music.suspended());
            music.sync(title,true);REQUIRE(!music.suspended() && music.activeClip()==120);
            title.open(Screen::Intro);music.sync(title,true);
            REQUIRE(music.activeClip()==107 && !music.looping());
            title.open(Screen::Play);music.sync(title,true);REQUIRE(!music.activeClip());
            title.open(Screen::Title);music.sync(title,true);REQUIRE(music.activeClip()==120);
        }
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
        f.sounds=unsigned((1ull<<Count)-1);
        Effects mix;mix.sync(crowd);
        if(IsAudioDeviceReady()){
            REQUIRE(mix.playing);
            for(auto clip:mix.speech)REQUIRE(IsSoundValid(clip));
            int count=0;
            for(auto s:mix.sound)count+=IsSoundPlaying(s);
            REQUIRE(count<=5);
            crowd.muted=true;mix.sync(crowd);
            REQUIRE(mix.suspended);
            for(auto s:mix.sound)REQUIRE(!IsSoundPlaying(s));
            crowd.muted=false;mix.sync(crowd);
            REQUIRE(!mix.suspended);
            for(auto panel:{Screen::Settings,Screen::Letter}){
                crowd.previous=Screen::Pause;
                crowd.open(panel==Screen::Settings?Screen::Pause:Screen::Map);mix.sync(crowd);
                crowd.open(panel);mix.sync(crowd);
                REQUIRE(mix.playing && mix.suspended);
                crowd.open(Screen::Play);mix.sync(crowd);
                REQUIRE(mix.playing && !mix.suspended);
            }
            crowd.keeper.active=false;mix.sync(crowd);
            REQUIRE(!mix.playing);
            crowd.keeper.active=true;
        }
        render(art,crowd,canvas);
        Image sample=LoadImageFromTexture(canvas.texture);
        ImageFlipVertical(&sample);ExportImage(sample,"keeper-effects.png");UnloadImage(sample);
    }
    if(IsAudioDeviceReady())CloseAudioDevice();
    // Check the new sheets and timing independently of movement and damage.
    for(auto sheet:{art.sheet,art.hammerSheet}){
        REQUIRE(sheet.width*(sheet.id==art.sheet.id?10:9)==sheet.height*8);
        Combat f;
        Runner runner;
        f.hammer=sheet.id==art.hammerSheet.id;
        runner.vx=Speed;
        bool poses[56]{};
        for(int i=0;i<16;i++){
            runner.stride=5.f*i;
            int pose=runner.pose();
            REQUIRE(pose>=0 && pose<56 && !poses[pose]);
            poses[pose]=true;
        }
        int contacts=0, changes=0, previous=-1;
        for(f.attack=f.hammer?80:48;f.attack>0;--f.attack){
            int pose=f.frame(runner);
            REQUIRE(pose>=24 && pose<56);
            contacts+=f.inArc();
            changes+=pose!=previous;
            if(f.hammer && f.attack==40)REQUIRE(pose==28);
            previous=pose;
        }
        REQUIRE(changes==14 && contacts==(f.hammer?20:18));
    }
    {
        Game training(store);
        training.enterWorld(false,true);
        REQUIRE(training.fight.trained);
        training.fight.stopped=200;
        Input book;book.techniques=true;
        training.step(book,Tick);training.step({},.08f);
        REQUIRE(training.screen==Screen::Techniques && training.fight.stopped==200);
        training.step(book,Tick);REQUIRE(training.screen==Screen::Play);
        Checkpoint legacy{FileState::Valid,LampX,523,Court,5,false,false,false,true,true};
        training.save=legacy;training.enterWorld(true);
        REQUIRE(training.stairsOpen() && training.fight.trained);
        Combat chain;
        Runner fighter;
        fighter.place(Gallery,417,451);
        chain.stopped=500;chain.trained=true;
        for(int i=0;i<180;i++){
            bool press=i==0 || i==26 || i==79;
            chain.update(fighter,0,false,false,false,press,false);
        }
        REQUIRE(chain.sentry.hp==3 && chain.energy==20 && !chain.attack);
        Combat f;
        Runner actor;
        actor.place(Court,280,523);
        auto swing=[&]{
            f.update(actor,0,false,false,false,true,false);
            int dmg=f.damage();
            while(f.attack)f.update(actor,0,false,false,false,false,false);
            return dmg;
        };
        REQUIRE(swing()==1 && swing()==1 && swing()==1 && !f.combo);
        f.trained=true;
        REQUIRE(swing()==1 && swing()==1 && swing()==2 && !f.combo);
        REQUIRE(swing()==1);
        for(int i=0;i<31;i++)f.update(actor,0,false,false,false,false,false);
        REQUIRE(!f.combo);
        f.update(actor,0,true,false,true,true,false);
        REQUIRE(f.aerial && f.damage()==2);
    }
    {
        Combat f; f.hammer=true;f.stopped=500;
        Runner actor;actor.place(Gallery,417,451);
        auto swing=[&](bool press,bool held){
            f.update(actor,0,false,false,false,press,false,false,false,false,held);
        };
        for(int i=0;i<180;i++)swing(i==0 || i==55,false);
        REQUIRE(f.sentry.hp==2 && f.energy==20 && !f.attack);
        f.sentry.hp=7;
        for(int i=0;i<120;i++)swing(i==0,true);
        REQUIRE(f.attack==56 && f.charge==Combat::FullCharge && f.sentry.hp==7);
        Combat interrupted=f;interrupted.stopped=0;
        REQUIRE(interrupted.takeHit() && !interrupted.charge && !interrupted.attack);
        REQUIRE(!interrupted.charged && !interrupted.combo && !interrupted.queued);
        for(int i=0;i<45;i++)swing(false,false);
        REQUIRE(f.sentry.hp==2 && f.charged);
        for(int i=0;i<60;i++)swing(false,false);
        REQUIRE(!f.attack && !f.charged);
    }
    for(bool heavy:{false,true}){
        Combat f;f.trained=true;f.hammer=heavy;f.stopped=240;
        Runner actor;actor.place(Gallery,430,451);
        f.update(actor,0,false,false,false,true,true,false,false,false,false,true);
        REQUIRE(!f.dive && f.guard);
        for(int i=0;i<22;i++)f.update(actor,0,i==0,false,true,false,false);
        REQUIRE(!actor.grounded && !f.descent);
        f.descent=true;
        f.update(actor,0,false,false,false,true,!heavy,false,false,false,false,!heavy);
        REQUIRE(f.dive && f.attack==33 && f.sentry.hp==7);
        for(int i=0;i<75;i++)f.update(actor,0,false,false,false,false,false);
        REQUIRE(actor.grounded && f.sentry.hp==4 && !f.dive && !f.attack);
        Game plunge(store);plunge.enterWorld(false,true);
        plunge.spawn(Gallery,940,451);
        plunge.hero.grounded=false;plunge.fight.hammer=heavy;
        plunge.strikeQueued=true;
        Input down;down.down=true;
        plunge.tick(down);
        REQUIRE(plunge.fight.dive && !plunge.fight.inArc());
        for(int i=0;i<90 && plunge.fight.dive;i++)plunge.tick({});
        REQUIRE(!plunge.fight.dive && !plunge.fight.attack);
    }
    {
        Crawler armor{1070};
        armor.start(Action::Turning,22);
        armor.recoil(1,1,465,1080);
        REQUIRE(armor.braced());
        armor.recoil(3,1,465,1080);
        REQUIRE(armor.x==1080 && armor.resist && armor.action==Action::Stunned);
        armor.start(Action::Tracking,0);
        armor.recoil(3,-1,465,1080);
        REQUIRE(armor.action==Action::Tracking && armor.x==1080);
        armor.resist=0;armor.start(Action::Locked,45);
        armor.recoil(3,-1,465,1080);
        REQUIRE(armor.action==Action::Locked && armor.remaining==45);
        {
            Combat f;f.pipes=4;f.resetPair();Runner h;h.place(Flues,515,451);
            f.viewX=760;f.viewHalf=470;
            for(int i=0;i<119;i++)f.sporeAttack(h);
            REQUIRE(f.cycle==119);
            f.viewX=330;f.sporeAttack(h);
            REQUIRE(!f.cycle && !f.sporeShot);
            f.viewX=760;f.stopped=50;f.sporeAttack(h);
            REQUIRE(!f.cycle);
        }
        for(bool hammer:{false,true})for(int section=0;section<4;section++){
            Combat f;f.hammer=hammer;f.trained=true;f.pipes=section==2?5:section*2;f.resetPair();f.worker.x=750;
            f.stopped=400;f.active=true;f.spirit=0;
            Runner actor;actor.place(Room(Stairs+section),690,451);
            for(int n=0;n<190;n++){
                bool press=n==0 || (hammer?n==55:n==26 || n==79);
                f.update(actor,0,false,false,false,press,false);
            }
            REQUIRE(f.worker.hp==f.workerLife()-(hammer?5:4) && f.energy==20);
        }
    }
    {
        Combat f;f.trained=true;f.combo=1;
        f.earn();f.combo=2;f.earn();f.combo=3;f.earn();
        REQUIRE(f.energy==20);
        f.resetString();f.earn(20);REQUIRE(f.energy==40);
        f.energy=99;f.earn();REQUIRE(f.energy==100);
        REQUIRE(Effects::samples(Backhand)!=Effects::samples(Thrust));
        REQUIRE(Effects::samples(DiveHit)!=Effects::samples(HammerDrop));
        Game before=g;
        g.enterWorld(false,true);
        g.fight.hammer=true;
        Input hold;hold.strike=true;hold.holdingStrike=true;
        g.step(hold,Tick);hold.strike=false;
        for(int n=0;n<95;n++)g.step(hold,Tick);
        REQUIRE(g.fight.charge==Combat::FullCharge && (g.fight.sounds&(1u<<ChargeReady)));
        snapshot("charged-smash.png");
        key(&Input::techniques);snapshot("manual-practice.png");
        key(&Input::techniques);
        for(int n=0;n<20;n++)g.step({},Tick);
        REQUIRE(g.fight.charged && (g.fight.sounds&(1u<<HammerDrop)));
        snapshot("hammer-drop.png");
        g.options.reduced=true;g.muted=true;
        snapshot("hammer-reduced.png");
        g=before;
    }
    // Branches must be traversable without a core, hammer or Chronobell.
    {
        Game original=g;
        // Phase 18 used the old lift and pressure doors as stable save locations.
        for(int r=Stairs;r<=Valve;r++){
            Checkpoint old{FileState::Valid,r==Valve?1550:1530,int(sites[r][1].y),Room(r),7,true,false,false,true,true};
            old.pipes=2*(r-Stairs+1);
            REQUIRE(store.saveWorld(old));
            g=Game(store);confirm();
            REQUIRE(g.hero.grounded && g.hero.room==r && !g.discoveries && !g.discovered(Pump));
        }
        Checkpoint finished{FileState::Valid,1470,451,Gallery,7,true,true,true,true,true,2,false,9,true,2,true,true,true};
        REQUIRE(store.saveWorld(finished));
        g=Game(store);confirm();
        REQUIRE(g.completed && g.hero.x==LandingX && g.nearby()==1 && g.fight.hammer && g.bell);
        fs::remove(store.worldFile());
        g=Game(store);g.enterWorld(false);
        g.fight.lamp=true;g.fight.bug.hp=0;
        auto walkTo=[&](float x){
            Input right;right.move=1;
            for(int i=0;i<900 && g.hero.x<x;i++)g.step(right,Tick);
        };
        auto jumpAt=[&](int x){
            walkTo(float(x));
            Input jump;jump.move=1;jump.jump=jump.held=true;
            for(int i=0;i<120;i++){
                g.step(jump,Tick);jump.jump=false;
                if(g.hero.grounded)break;
            }
        };
        auto stop=[&]{for(int i=0;i<40;i++)g.step({},Tick);};
        g.spawn(Court,1430,283);
        jumpAt(1620);walkTo(1898);stop();key(&Input::interact);
        REQUIRE(g.hero.room==Court && g.discoveries==TowerBit);
        for(auto b:branches){
            if(b.room==Chapel){
                g.fight.trained=true;g.fight.restoreSpan(2);
                g.spawn(Gallery,514,451);jumpAt(551);stop();
            }else{
                if(b.room==Forge){g.fight.pipes=4;g.gapSeen=true;}
                if(b.room==Canal)g.fight.pipes=8;
                g.spawn(b.parent,b.x-180,b.y);walkTo(float(b.x-12));stop();
            }
            REQUIRE(g.beside(b.x,b.y));
            int waves=g.fight.pipes;
            key(&Input::interact);
            REQUIRE(g.hero.room==b.room && g.nearby()==0 && g.discovered(b.room));
            REQUIRE(!g.fight.sealed(b.room) && !g.hero.hasCore && !g.bell && !g.ownsHammer);
            g=Game(store);confirm();
            REQUIRE(g.hero.room==b.room && g.hero.grounded && g.discovered(b.room));
            REQUIRE(g.fight.pipes==waves && (b.room!=Vault || (!g.stairsOpen() && !g.fight.trained && !g.fight.descent)));
            key(&Input::interact);
            REQUIRE(g.hero.room==b.parent && g.beside(b.x,b.y));
            key(&Input::interact);
            if(b.room==Vault){jumpAt(220);jumpAt(450);jumpAt(730);jumpAt(963);}
            if(b.room==Chapel){jumpAt(205);jumpAt(435);jumpAt(692);jumpAt(935);}
            if(b.room==Forge){jumpAt(442);jumpAt(1070);}
            if(b.room==Canal){jumpAt(260);jumpAt(630);jumpAt(980);jumpAt(1295);}
            walkTo(sites[b.room][1].x-12);stop();
            REQUIRE(g.nearby()==1 && g.hero.grounded);
            REQUIRE(g.cameraX>extent(b.room)/2 && g.cameraX<=extent(b.room)-640/g.zoom+1);
            snapshot(TextFormat("branch-%d.png",int(b.room)));
            if(b.room==Canal){
                key(&Input::letter);
                REQUIRE(g.district && g.districtRooms[g.districtIndex]==Canal);
                snapshot("district.png");
                click(163,158);REQUIRE(g.districtRooms[g.districtIndex]==Chapel);
                key(&Input::adjust);REQUIRE(!g.district);
                click(640,72);REQUIRE(g.district);back();
            }
            key(&Input::interact);
            REQUIRE(g.hero.room==b.parent && g.fight.pipes==waves);
        }
        REQUIRE(g.discoveries==31 && store.readCheckpoint().discoveries==31);
        auto saved=store.readCheckpoint();
        saved.discoveries=32;REQUIRE(!store.saveWorld(saved));
        REQUIRE(store.readCheckpoint().discoveries==31);
        saved.discoveries=31|cacheFor(Canal)->bit;
        REQUIRE(!store.saveWorld(saved));
        g.spawn(Canal,1492,430);
        key(&Input::interact);
        REQUIRE(!g.claimed(*cacheFor(Canal)));
        g.spawn(Canal,1640,430);
        REQUIRE(g.fight.worker.hp==14);
        g.fight.stopped=600;
        for(int i=0;i<600 && g.fight.worker.hp;i++){
            g.strikeQueued=!g.fight.attack;g.tick({});
        }
        REQUIRE(!g.fight.worker.hp && (store.readCheckpoint().discoveries&TidejawBit));
        g.spawn(Canal,116,440);
        REQUIRE(!g.fight.worker.hp);
        for(auto& cache:caches){
            auto r=cache.room;
            g.spawn(r,116,int(sites[r][0].y));
            g.hero.place(r,cache.site.x,cache.site.y);g.camera(true);
            g.toastTime=0;
            snapshot(TextFormat("cache-%d.png",int(r)));
            int before=g.discoveries;
            g.writable=false;key(&Input::interact);
            REQUIRE(g.discoveries==before);
            g.writable=true;key(&Input::interact);
            REQUIRE(g.claimed(cache) && g.discoveries==(before|cache.bit));
            if(r==Chapel){
                key(&Input::letter);snapshot("chapel-claimed.png");back();
            }
            key(&Input::interact);
            REQUIRE(g.discoveries==(before|cache.bit));
            if(r==Canal)REQUIRE(g.nearby()==0 && g.hero.room==Canal);
            g=Game(store);confirm();
            REQUIRE(g.hero.room==r && g.claimed(cache));
            key(&Input::interact);
            REQUIRE(g.hero.room==entrance(r).parent && g.claimed(cache));
        }
        g.fight.fallen=153;g.tick({});
        REQUIRE(g.hero.room==Court);
        for(auto& cache:caches)REQUIRE(g.claimed(cache));
        g.fight.pipes=9;g.spawn(Court,460,523);
        key(&Input::interact);
        REQUIRE(g.hero.room==Stairs && !g.fight.sealed(Stairs) && g.record());
        for(int r=Stairs;r<=Valve;r++){
            g.hero.place(Room(r),sites[r][1].x,sites[r][1].y);
            key(&Input::interact);
            REQUIRE(g.hero.room==(r==Valve?Pump:Room(r+1)) && g.shortcut());
            REQUIRE(store.readCheckpoint().room==g.hero.room);
        }
        key(&Input::letter);
        if(!g.district)key(&Input::adjust);
        snapshot("district-shortcut.png");
        REQUIRE(g.brassStock()==12 && g.steelStock()==2);
        // Real victory, recruitment and exclusive forging.
        g.discoveries=discoveryBit(Forge);
        g.fight.pipes=4;
        g.spawn(Forge,1390,425);g.open(Screen::Play);
        REQUIRE(g.brassStock()==8 && g.steelStock()==1 && g.record());
        g.equip(3);REQUIRE(!g.fight.ferrin);
        key(&Input::interact);snapshot("forge-dormant.png");confirm();
        REQUIRE(g.fight.smith);
        key(&Input::interact);REQUIRE(!g.fight.smith && !g.restored());
        key(&Input::interact);confirm();
        int poses=0;
        for(int i=0;i<12000 && g.fight.smith;i++){
            auto& f=g.fight;auto& b=f.worker;
            Input a;float dx=b.x-g.hero.x;
            if(b.action==Action::Locked && !(poses&(1<<f.pattern))){
                poses|=1<<f.pattern;snapshot(TextFormat("smith-%d.png",f.pattern));
            }
            if(b.action==Action::Turning){
                a.move=dx>0?1:-1;a.strike=std::abs(dx)<74 && !f.attack;
            }else if(!f.pattern)a.guard=true;
            else if(b.action==Action::Locked && b.remaining<25){a.jump=g.hero.grounded;a.held=true;}
            else a.held=true;
            g.step(a,Tick);
        }
        REQUIRE(poses==7 && g.restored() && !g.canForge() && !g.fight.ferrin);
        REQUIRE(store.readCheckpoint().discoveries&SmithBit);
        g=Game(store);confirm();
        g.hero.place(Forge,1390,425);g.camera(true);
        g.safeX=1390;
        key(&Input::interact);confirm();REQUIRE(!g.fight.reinforced);back();
        Input pick;pick.weapon=3;g.step(pick,Tick);
        REQUIRE(g.fight.ferrin && g.fight.hammer && g.canForge());
        snapshot("ferrin.png");
        key(&Input::letter);key(&Input::materials);confirm();
        REQUIRE(g.inventory && !g.fight.reinforced);
        back();back();key(&Input::interact);
        REQUIRE(g.canForge() && g.inventory);
        snapshot("forge-preview.png");
        g.disk.folder.clear();confirm();
        REQUIRE(g.forgeFailed && !g.fight.reinforced && g.steelStock()==1 && g.brassStock()==8);
        REQUIRE(!(store.readCheckpoint().discoveries&ReinforcedBit));
        g.disk=store;confirm();
        REQUIRE(!g.inventory && g.fight.reinforced && g.steelStock()==0 && g.brassStock()==2);
        g=Game(store);confirm();
        REQUIRE(g.fight.reinforced && g.fight.ferrin && g.atForge() && !g.canForge());
        Game equippedSmith=g;
        Input moveSmith;moveSmith.move=-1;
        for(int i=0;i<28;i++)g.step(moveSmith,Tick);
        REQUIRE(g.hero.x<1390 && g.fight.ferrin);
        snapshot("ferrin-run.png");
        key(&Input::strike);
        for(int i=0;i<43;i++)g.step({},Tick);
        REQUIRE(g.fight.inArc() && g.fight.damage()==2);
        snapshot("ferrin-strike.png");
        g=equippedSmith;
        g.equip(1);REQUIRE(!g.fight.ferrin && !g.fight.hammer);
        key(&Input::interact);confirm();back();
        REQUIRE(g.brassStock()==2 && g.steelStock()==0);
        Combat blade=g.fight;blade.hammer=false;
        int total=0;
        for(int i=1;i<=3;i++){blade.combo=i;total+=blade.damage();}
        REQUIRE(total==5 && blade.damage()==3);
        blade.special=true;REQUIRE(blade.damage()==2);
        blade.special=false;blade.hammer=true;blade.combo=2;REQUIRE(blade.damage()==3);
        g.fight.fallen=153;g.tick({});
        REQUIRE(g.fight.reinforced && g.brassStock()==2);
        g.enterWorld(false,true);
        REQUIRE(!g.fight.reinforced && !g.canForge() && !g.brassStock() && !g.steelStock());
        REQUIRE(store.readCheckpoint().discoveries&ReinforcedBit);
        fs::remove(store.worldFile());
        g=original;
    }
    {
        Game original=g;
        g.open(Screen::Play);
        g.writable=false;g.worldTime=4;
        for(int i=0;i<RoomCount;i++){
            Room room=Room(i);
            g.spawn(room,int(sites[i][0].x)+20,int(sites[i][0].y));
            g.options.reduced=false;g.toastTime=0;
            g.zoom=1.f;g.camera(true);
            snapshot(TextFormat("scene-%d.png",i));
        }
        for(int i=0;i<2;i++){
            g=original;g.open(Screen::Play);g.fight.descent=true;
            g.spawn(Boilers,540,451);
            g.fight.pipes=2;g.fight.resetPair();
            g.fight.active=true;g.fight.cycle=81;g.fight.vent=625;
            g.fight.worker.start(Action::Locked,58);
            g.options.reduced=i==0;
            g.zoom=i?1.35f:1.f;g.camera(true);
            snapshot(i?"warning-close.png":"warning-wide.png");
            g.enterWorld(false,true);g.hero.x=1770;
            g.keeper.active=true;g.keeper.time=123;
            g.keeper.pattern=Keeper::Plume;g.keeper.target=1810;
            g.zoom=i?1.35f:1.f;g.camera(true);
            snapshot(i?"keeper-close.png":"keeper-wide.png");
        }
        g=original;
    }
    Game arsenal=g;
    key(&Input::gunnerPractice);
    REQUIRE(g.practice && !g.writable && g.keeper.gunner && g.keeper.hp==Keeper::GunMax);
    key(&Input::boss);
    REQUIRE(!g.keeper.gunner && g.keeper.hp==Keeper::Max);
    g.hero.x=1910;g.keeper.active=true;g.keeper.hp=1;g.keeper.time=Keeper::Attack+1;
    g.fight.attack=28;g.fight.wind=1;
    for(int i=0;i<30 && !g.keeper.gunner;i++)g.tick({});
    REQUIRE(g.keeper.gunner && g.keeper.active && g.keeper.hp==Keeper::GunMax && !g.hero.hasCore);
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
        Game saved=g;
        for(int height:{720,1080}){
            resizeCanvas(canvas,height/720.f);
            for(int direction:{-1,1})for(bool heavy:{false,true}){
                g.hero.facing=g.fight.wind=direction;
                g.fight.hammer=heavy;
                g.fight.attack=heavy?40:24;
                std::string name=std::string(heavy?"hammer":"blade")+
                    (direction>0?"-right-":"-left-")+std::to_string(height)+".png";
                snapshot(name.c_str());
            }
        }
        g=saved;
        resizeCanvas(canvas,1);
    }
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
    REQUIRE(g.keeper.hp==Keeper::Max-2 && !g.fight.attack);
    pick.weapon=1;
    g=arsenal;
    Game rehearsal=g;
    rehearsal.enterWorld(false,true);
    rehearsal.hero.hasCore=true;
    rehearsal.spawn(Gallery,LandingX,451);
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
    click(180,512);REQUIRE(g.screen==Screen::Techniques);
    snapshot("manual-locked.png");
    click(1050,650);REQUIRE(g.screen==Screen::Title);
    g=Game(store);
    click(180,340);
    REQUIRE(g.screen==Screen::Title);
    move(-1);
    REQUIRE(g.selected==4);
    move(1);
    REQUIRE(g.selected==1);
    move(1);
    confirm();
    REQUIRE(g.screen==Screen::Settings);
    snapshot("settings.png");
    click(170,330);click(170,389);click(170,450);
    auto levels=store.readSettings();
    REQUIRE(!levels.voice && !levels.music && !levels.effects);
    // Volume arrows follow the pressed key even if the opposite movement key is held.
    Input volume;volume.adjust=true;volume.volumeStep=1;volume.move=-1;
    g.step(volume,Tick);REQUIRE(g.options.effects==1 && store.readSettings().effects==1);
    volume.volumeStep=-1;volume.move=1;
    g.step(volume,Tick);g.step(volume,Tick);REQUIRE(!g.options.effects);
    g.options.voice=g.options.music=g.options.effects=10;g.selected=0;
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
    REQUIRE(g.screen==Screen::Techniques);
    back();move(1);confirm();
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
        click(170,510);click(146,505);
        REQUIRE(g.screen==Screen::Title && g.save.x==x);
    }
    for(auto view : {Viewport(1920,1080),Viewport(800,600),Viewport(2048,900),Viewport(3840,2160),Viewport(900,1600)}) {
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
    g.fight.combo=2;g.fight.window=25;
    key(&Input::interact);
    REQUIRE(!g.fight.combo && !g.fight.window);
    REQUIRE(g.fight.hammer && store.readCheckpoint().weapons==2 && !g.atBench());
    g=Game(store);confirm();
    REQUIRE(g.ownsHammer && g.fight.hammer);
    g.hero.place(Stairs,560,451);
    Input cast;cast.cast=true;
    g.tick({});
    g.step(cast,Tick);
    for(int n=0;n<40;n++)g.tick({});
    REQUIRE(g.fight.flying && g.fight.worker.hp==g.fight.workerLife() && g.fight.bolt.x==g.hero.x+49);
    for(int n=0;n<24 && g.fight.flying;n++)g.tick({});
    REQUIRE(g.fight.worker.hp==g.fight.workerLife()-2 && g.fight.spirit==2 && g.fight.arcs==2 && g.fight.energy==10);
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
    g.fight.pipes=0;g.spawn(Stairs,540,451);g.fight.cycle=110;g.fight.vent=540;g.fight.stopped=40;
    for(int i=0;i<40;i++)g.tick({});
    REQUIRE(g.fight.cycle==110 && g.fight.life==MaxLife);
    g.tick({});REQUIRE(g.fight.life==MaxLife-1);
    for(bool exposed:{false,true}){
        g.enterWorld(false,true);g.hero.x=1910;g.keeper.active=true;
        g.keeper.time=exposed?Keeper::Attack+10:100;
        g.fight.stopped=600;
        for(int i=0;i<600;i++){g.strikeQueued=!g.fight.attack;g.tick({});}
        REQUIRE(g.keeper.hp==Keeper::Max-(exposed?Keeper::OpeningCap:0));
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
    // Exercise actual press, hold and release at different frame intervals.
    for(int hz:{30,60,144})for(bool hammer:{false,true})for(int sealLeft:{2,9}){
        auto prior=store.readCheckpoint();
        Game trial(store);trial.enterWorld(false,true);
        trial.hero.x=1910;trial.keeper.active=true;trial.keeper.time=Keeper::Attack+1;
        trial.keeper.hp=2*Keeper::Seal+sealLeft;
        auto& f=trial.fight;
        f.hammer=hammer;f.stopped=600;
        for(int i=0;i<hz*3;i++){
            Input action;
            action.strike=hammer?i==0:!f.attack;
            action.holdingStrike=hammer && i<hz;
            trial.step(action,1.f/hz);
        }
        REQUIRE(trial.keeper.hp==2*Keeper::Seal+std::max(0,sealLeft-4));
        REQUIRE(trial.keeper.struck && f.energy<=20 && f.stopped>0);
        REQUIRE(!trial.record() && Storage::encode(prior)==Storage::encode(store.readCheckpoint()));
    }
    {
        Game lapse(store);lapse.enterWorld(false,true);lapse.hero.x=1910;
        lapse.keeper.active=true;lapse.keeper.time=Keeper::Attack+2;
        lapse.fight.stopped=400;
        for(int n=0;n<225;n++){lapse.strikeQueued=n==0 || n==120;lapse.tick({});}
        REQUIRE(lapse.keeper.struck && lapse.keeper.hp==Keeper::Max-1);
    }
    // Every vent leaves a side reachable with a single grounded step.
    for(int phase=1;phase<=3;phase++)for(float x:{1380.f,1445.f,1800.f,1900.f,1940.f}){
        g.enterWorld(false,true);g.hero.x=x;
        auto& k=g.keeper;k.active=true;k.pattern=Keeper::Plume;k.hp=Keeper::Seal*(4-phase);k.target=x;k.time=122;
        Input escape;escape.dodge=true;escape.move=x-Keeper::Left<k.width()+35?1:-1;
        g.step(escape,Tick);
        for(int n=0;n<115;n++)g.tick({});
        REQUIRE(g.fight.life==MaxLife && !g.fight.shield && g.hero.grounded);
    }
    // A frozen counter window must not renew the double damage bonus.
    g.enterWorld(false,true);g.spawn(Court,510,523);
    g.fight.hammer=false;g.fight.bug=Crawler{563,-1,7};g.fight.bug.start(Action::Stunned,80);g.fight.bug.riposte=true;
    g.fight.stopped=130;
    for(int i=0;i<120;i++){g.strikeQueued=i==0 || i==60;g.tick({});}
    REQUIRE(g.fight.bug.hp==3 && !g.fight.bug.riposte);
    for(int i=0;i<100;i++)g.tick({});
    REQUIRE(g.fight.bug.action!=Action::Stunned);
    // End-to-end navigation through ordinary inputs at different render rates.
    for (int hz : {30,60,144}) for(bool tryLockedStairs : {false,true})
    for(int kit=0;kit<=(hz==60 && tryLockedStairs?2:0);kit++){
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
            if(hz==60 && tryLockedStairs)std::cout<<"Balance "<<loadout<<" stage "<<stage<<" seconds "<<seconds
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
        g.options.reduced=tryLockedStairs;
        g.muted=tryLockedStairs;
        float dt=1.f/hz;
        auto movie=(hz==30 && !tryLockedStairs && std::getenv("RECORD_ROUTE"))?std::fopen("route.rgba","wb"):nullptr;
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
        if(tryLockedStairs){
            run(132);stop();use();
            REQUIRE(g.hero.room==Court && !g.stairsOpen());
        }
        {
            climb();
            REQUIRE(g.hero.room==Gallery);
            REQUIRE(!g.fight.trained && g.fight.sentry.hp==7 && g.fight.wisp==4);
            if(hz==60)snapshot("manual-post.png");
            run(265);stop();use();
            REQUIRE(g.screen==Screen::Techniques && g.fight.trained && store.readCheckpoint().trained);
            if(hz==60)snapshot("manual-learned.png");
            back();
            REQUIRE(g.screen==Screen::Play);
            Game resumed(store);resumed.enterWorld(true);
            REQUIRE(resumed.fight.trained && !resumed.stairsOpen());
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
            REQUIRE(g.fight.descent==(sector>0));
            if(sector>0)REQUIRE(store.readCheckpoint().descent);
            if(sector%2){run(285);leap(1);}
            run(485);
            bool shot=false;
            for(int i=0;i<hz*70 && g.fight.sealed(g.hero.room);i++){
                auto& f=g.fight;
                Input a;
                float dx=(f.worker.hp?f.worker.x:f.spiritX())-g.hero.x;
                a.move=dx<0?-1:1;
                if(hz==60 && kit==0 && !shot && sector && (sector==2?f.cycle>60:f.committed())){
                    snapshot(TextFormat("guard-%d.png",sector));shot=true;
                }
                if(f.delay)a.move=0;
                else if(f.worker.hp && f.kind()==Combat::Kilnback && f.worker.action==Action::Locked && f.worker.remaining<32){
                    a.jump=g.hero.grounded;a.held=true;
                }else if(f.hasSpore() && f.spirit && f.cycle>=98 && f.cycle<190 && std::abs(g.hero.x-f.SporeX)>80){
                    a.guard=true;
                }else if(!f.hasSpore() && f.spirit && f.cycle>0 && f.cycle<142){
                    a.move=f.vent<760?1:-1;
                    if(std::abs(g.hero.x-f.vent)>85)a.move=0;
                    if(hz==60 && !shot && f.cycle>50){snapshot("chamber.png");shot=true;}
                }else if(f.worker.action==Action::Charging && std::abs(dx)<105)a.guard=true;
                else if(f.worker.hp || f.hasSpore() || f.cooling())a.strike=std::abs(dx)<74 && !f.attack;
                if(kit==2)a.weapon=f.worker.hp?1:2;
                sample(a);
                REQUIRE(!(f.worker.action==Action::Charging && f.spirit && f.cycle>0 && f.cycle<(f.hasSpore()?190:142)));
            }
            REQUIRE(g.hero.room==Stairs+sector && g.fight.pipes==2*sector+2);
            REQUIRE(store.readCheckpoint().pipes==g.fight.pipes);
            run(sector==2?1100:1120);leap(1);
            if(sector==2){run(1330);leap(1);}
            run(int(sites[g.hero.room][1].x)-16);stop();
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
            for(int i=0;i<hz*640 && k.hp && !g.fight.fallen;i++){
                Input a;
                float x=g.hero.x;
                farthest=std::max(farthest,x);
                if(!mode && hz==60 && k.move==3 && k.time==140)snapshot("wide.png");
                if(!mode && hz==60 && k.gunner && k.move==3 && k.time>=137 && k.time<=138)snapshot("ironspitter.png");
                if(k.open()){
                    a.move=1;
                    a.strike=!k.struck && x>k.center-Keeper::Reach+4 && !g.fight.attack;
                }else if(k.pattern==Keeper::Beam){
                    a.move=1;
                }else if(k.aimed()){
                    if(k.time<k.release()+k.duration() && std::abs(x-k.target)<k.width()+28)a.move=k.target>Keeper::Left+150?-1:1;
                    if(!plume && hz==60 && k.time>177 && !mode){snapshot("keeper-vent.png");plume=true;}
                }else if(!k.resolved){
                    float until=(k.wave()-x-19)/k.speed();
                    if(mode || k.move%2 || k.bullets()){
                        a.jump=until<32 && until>14 && g.hero.grounded;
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
            std::cout<<"Keeper "<<mode<<" rate "<<k.odds<<" vents "<<k.vents<<"/"<<k.decisions<<" hits "<<k.hits<<" connected "<<k.connected<<"/"<<k.openings<<" partial "<<k.partial<<" seconds "<<k.ticks/120.f<<" hp "<<k.hp<<"\n";
        };
        if(hz==60 && tryLockedStairs && !kit){
            Game saved=g;
            for(bool single:{true,false}){
                g=saved;g.writable=false;g.keeper.oneHit=single;
                duel(1);
                auto& result=g.keeper;
                std::cout<<"Comparison single="<<single<<" connected="<<result.connected<<"/"<<result.openings
                         <<" hits="<<result.hits<<" partial="<<result.partial<<" hp="<<result.hp<<"\n";
                REQUIRE(!result.hp);
            }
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
        run(LandingX+20);stop();use();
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
        std::cout<<"Route OK "<<hz<<" hz tried locked stairs "<<tryLockedStairs<<"\n";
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
    click(180,563);REQUIRE(g.quit);
    fs::remove(store.worldFile());
    fs::remove(store.settingsFile());
    fs::remove(store.folder);
    std::cout<<"PASS: navigation, state, focus, pause, protection, restart, viewport\n";
    return 0;
}





