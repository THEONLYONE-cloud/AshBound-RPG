using System;
using System.Linq; using System.Drawing;
using System.Drawing.Drawing2D;
using System.Drawing.Imaging;

// Offline sprite baker. All coordinates are in game pixels relative to the feet.
class Bellrunner {
    const string Ink="17172A", Gold="FFB522", Sun="FFDF6B", Amber="D47116", Coat="334373", Dark="20253F", Brass="C88130", Mint="AAFFE1";
    static Graphics g;
    static Color C(string hex){return ColorTranslator.FromHtml("#"+hex);}
    static Pen Outline(float w, string c=Ink){
        return new Pen(C(c),w){ LineJoin=LineJoin.Round, StartCap=LineCap.Round, EndCap=LineCap.Round };
    }
    static PointF[] Points(float[] p){
        var v=new PointF[p.Length/2];
        for(int i=0;i<v.Length;i++) v[i]=new PointF(p[2*i],p[2*i+1]);
        return v;
    }
    static void Shape(string color, float stroke, params float[] p){
        var v=Points(p);
        using(var brush=new SolidBrush(C(color)))g.FillPolygon(brush,v);
        if(stroke>0)using(var pen=Outline(stroke))g.DrawPolygon(pen,v);
    }
    static void Line(string color,float w,params float[] p){
        using(var pen=Outline(w,color))g.DrawLines(pen,Points(p));
    }
    static void Oval(string fill,float x,float y,float a,float b,float width=1){
        using(var brush=new SolidBrush(C(fill)))g.FillEllipse(brush,x-a,y-b,2*a,2*b);
        if(width>0)using(var pen=Outline(width))g.DrawEllipse(pen,x-a,y-b,2*a,2*b);
    }
    static void Leg(float hip,float kneeX,float kneeY,float footX,float footY,float angle,bool front){
        string pant=front?"524454":"342E40";
        var joints=new float[]{0,hip,kneeX,kneeY,footX,footY};
        Line(Ink,10,joints);
        Line(pant,7.4f,joints);
        Line(Ink,8,footX,footY,footX+(kneeX-footX)*.5f,footY+(kneeY-footY)*.5f);
        if(front){
            Line("826059",1.6f,1,hip-2,kneeX+1,kneeY-2);
            Line("45363D",4,footX,footY,footX+(kneeX-footX)*.45f,footY+(kneeY-footY)*.45f);
        }
        // Keep the lowest point of a planted sole level while the heel rolls.
        if(footY>=-5 && Math.Abs(angle)<30){
            double r=angle*Math.PI/180;
            footY=-(float)(4*Math.Cos(r)+Math.Max(-4*Math.Sin(r),9*Math.Sin(r))+.9);
        }
        var saved=g.Save();
        g.TranslateTransform(footX,footY);
        g.RotateTransform(angle);
        Shape(front?"553935":"302431",1.3f,-4,-3,3,-3,4,0,8,1,9,4,-4,4);
        Line(Ink,1.8f,-4,4,9,4);
        Line(front?Brass:"8D5530",1.4f,-3,-2,2,-2);
        Line(front?"E9AE64":"97704A",1.1f,4,.5f,7,1.5f);
        Line(front?"9C6142":"58343A",1.2f,-3,2,0,2);
        g.Restore(saved);
    }
    static void Arm(float x,float y,float elbowX,float elbowY,float handX,float handY,bool near){
        var path=new float[]{x,y,elbowX,elbowY,handX,handY};
        Line(Ink,7.5f,path);
        Line(near?"B87042":"845234",5,path);
        Line(near?Coat:Dark,5.6f,x,y,elbowX,elbowY);
        Oval(near?"9D552F":"653730",elbowX,elbowY,3.6f,3.4f,.95f);
        Line(near?"FFD388":"B28A68",1.6f,elbowX-2,elbowY-1,elbowX,elbowY-2,elbowX+2,elbowY-1);
        Oval(near?"7D452F":"57302A",handX,handY,4,4.4f,1.4f);
        Line(near?"CA8340":"9B6030",1.1f,handX-2,handY-2,handX,handY-3,handX+2,handY-2);
    }
    static bool hammer;
    static void Thunderfall(float x,float y,float angle){
        var state=g.Save();
        g.TranslateTransform(x,y);g.RotateTransform(angle);
        Line(Ink,6,-8,0,28,0);
        Line("935235",3,-8,0,28,0);
        for(int j=5;j<20;j+=4)Line(Brass,1.8f,j,-2,j+1,2);
        Oval(Gold,-8,0,3,3,1);
        Shape("35445F",1.6f,19,-10,23,-13,32,-13,35,-10,35,10,32,13,23,13,19,10);
        foreach(int s in new int[]{-1,1}){
            Shape(Brass,1,18,8*s,36,8*s,36,13*s,18,13*s);
            Line(Sun,1.4f,20,11*s,33,11*s);
        }
        for(int j=-6;j<=6;j+=3)Line("DA8039",2.1f,21,j,33,j-1);
        Oval(Ink,27,0,6,6,0);
        Oval(Mint,27,0,4,4,0);
        Shape("1F6974",0,27,-4,30,0,27,4,24,0);
        Line("FCFFF1",1.5f,28,-3,25,0,29,0,26,3);
        g.Restore(state);
    }
    static void Sword(float x,float y,float angle){
        var saved=g.Save();
        g.TranslateTransform(x,y);
        g.RotateTransform(angle);
        Shape("DBFFEA",1.35f,4,-2.6f,23,-2.2f,30,0,23,2.4f,4,2.5f);
        Shape("78C3B6",0,6,.1f,26,.2f,22,1.8f,6,2);
        Line("FFFFFF",1,7,-1.6f,22,-1.3f,27,-.4f);
        Line(Ink,3.7f,-5,0,4,0);
        Line(Brass,1.6f,-5,0,4,0);
        Shape(Gold,1.2f,3,-5,5,-5,6,-2,6,3,5,5,3,5,2,1);
        Oval(Mint,4,0,1.6f,1.6f,.8f);
        g.Restore(saved);
    }
    static void Ribbon(float x,float y,float length,float drop,float phase,bool front){
        const int N=28;
        var points=new PointF[N*2];
        for(int i=0;i<N;i++){
            float t=(float)i/(N-1);
            float wave=(float)(Math.Sin(6.4*t-phase)*3.6+Math.Sin(10*t-2*phase)*1.2)*t;
            float cy=y+drop*t+wave;
            float radius=(front?3.1f:2.2f)*(float)Math.Min(1,(1-t)*4);
            points[i]=new PointF(x-length*t,cy-radius);
            points[2*N-1-i]=new PointF(x-length*t,cy+radius);
        }
        using(var brush=new SolidBrush(C(front?Gold:Amber)))g.FillPolygon(brush,points);
        using(var pen=Outline(1.1f))g.DrawPolygon(pen,points);
        if(front){
            using(var pen=Outline(1.25f,Sun))g.DrawLines(pen,new ArraySegment<PointF>(points,1,20).ToArray());
            for(int i=17;i<=19;i+=2)
                Line(i==17?Amber:"FFF1A3",1,points[i].X,points[i].Y+.6f,points[i+1].X,points[2*N-2-i].Y-.6f);
        }
    }
    static void Body(float lean,bool blink){
        Shape(Dark,1.4f,-7,-20,2,-21,6,-17,8,-4,10,1,-8,2,-6,-7);
        Shape(Coat,1,-7,-19,0,-20,3,-13,4,-6,0,1,-10,3,-7,-7);
        Shape("27365B",1,-7,-9,-2,-5,-6,3,-15,5,-11,0);
        Line(Brass,1.1f,-12,3,-7,2,-4,-1);
        Line("8096D0",1.2f,-6,-17,-2,-17,0,-14);
        Line("A87238",1.7f,1,-16,5,-4);
        Shape("53322F",1,-6,-5,6,-6,7,-2,-6,-1);
        Shape(Brass,.7f,2,-6,6,-6,6,-2,2,-2);
        Oval(Gold,2,-10,1,1,.4f);
        // Ear, fringe, and a tilted peaked cap.
        var head=g.Save();
        g.TranslateTransform(0,-27);
        g.RotateTransform(-lean*.63f);
        Shape("D98A4C",1.4f,-6,-6,7,-6,8,-1,10,1,8,2,7,6,2,8,-6,4);
        Shape("FFC075",0,2,-4,7,-4,7,0,8,1,7,1,6,5,3,5,1,2);
        Shape("201F31",1,-10,-4,2,-7,7,-5,2,-3,0,1,-2,0,-3,6,-9,5,-7,2,-11,2);
        Oval("E99856",-2,1,2,2.5f,.8f);
        if(blink)Line(Ink,1.1f,4,0,6,0);
        else{
            Oval(Ink,5,0,1.35f,2.35f,0);
            Oval("FFFCEE",5.4f,-.9f,.53f,.65f,0);
        }
        Line(Ink,1,3,-3,6,-3.6f);
        Line(Ink,.75f,5,4,7,3.7f);
        Shape(Coat,1.3f,-9,-3,-13,-7,-8,-10,1,-13,5,-13,7,-10,6,-6);
        Shape("52619A",0,-11,-7,-7,-10,3,-12,-1,-10);
        Shape(Ink,1,-9,-3,5,-8,11,-8,10,-6,-8,-1);
        Oval(Brass,3,-8,2.1f,2.7f,.9f);
        Line(Sun,1.2f,3,-9,3,-7);
        Line("879AD6",1,-10,-7,-7,-9,-2,-11);
        Line(Brass,.9f,6,-6,10,-7);
        g.Restore(head);
        Shape(Gold,1.2f,-11,-22,-6,-23,2,-21,8,-22,6,-17,0,-16,-9,-18);
        Line(Sun,1.2f,-6,-22,1,-20,6,-21);
        Shape(Amber,.8f,-8,-19,3,-17,0,-15,-6,-16);
        Shape("774429",1.4f,-12,-16,-6,-17,-5,-4,-11,-3,-14,-9);
        Oval(Brass,-10,-15,6.7f,7,1.3f);
        Oval(Mint,-10,-15,4.9f,5.1f,1);
        Line(Ink,1.1f,-10,-14,-8,-18);
        Oval(Ink,-10,-14,1,1,0);
        Line("ECFFF4",1.2f,-13,-16,-12,-18);
    }
    // Knee, ankle and boot rotation at contact, compression, passing and flight.
    static readonly float[,] stride={
        {11,-15,14,-4,-10},{6,-13,4,-5,0},{1,-14,-6,-5,2},{-6,-16,-16,-9,26},
        {-8,-14,-20,-16,55},{-6,-13,-16,-22,78},{5,-15,-7,-17,58},{12,-18,5,-11,16}
    };
    static float Mix(float a,float b,float t){return a+(b-a)*t;}
    static float[] RunLeg(int n,float t){
        var l=new float[5];
        for(int i=0;i<5;i++)l[i]=Mix(stride[n%8,i],stride[(n+1)%8,i],t);
        return l;
    }
    static void DrawPose(int frame){
        // The original 42 pose IDs remain stable. Insert a passing pose between
        // each stride key and six extra poses along the weapon arc.
        int impact=frame-(hammer?64:72);
        if(impact>=0)frame=24+impact;
        int follow=frame>=56?frame-56:-1;
        if(follow>=0)frame=24+follow%8;
        bool passing=frame>=42 && frame<50;
        int extra=frame>=50?frame-50:-1;
        if(passing)frame=4+frame-42;
        if(extra>=0)frame=24+new int[]{0,1,2,3,4,6}[extra];
        float hip=-24, lean=3, phase=frame*1.57f, drop=11, len=31;
        float hx=5,hy=0,angle=27,elbow=-5,farX=9,farY=0;
        float[] near={-1,-14,-6,-5,0}, far={8,-14,6,-5,0};
        if(frame<4){
            hip+=frame==1?1:frame==2?-1:0;
            phase=frame==1?1.1f:frame==2?-1.1f:0;
            drop+=frame==1?1:frame==2?-1:0;
            angle+=3*(float)Math.Sin(phase);
        }else if(frame<12){
            int n=frame-4;
            float t=passing?.5f:0;
            phase=(n+t)*.7854f;
            float swing=(float)Math.Cos(phase);
            hip=-23+2.2f*(float)Math.Sin(phase*2);
            lean=30+3*(float)Math.Sin(phase*2);
            near=RunLeg(n,t);
            far=RunLeg(n+4,t);
            len=47+2*swing;drop=(hammer?-11:-5)+2*(float)Math.Sin(phase*2);
            hx=-9-8*swing; hy=-3-4*swing*swing;
            angle=162+10*swing;
            elbow=-5-5*swing;
            farX=14+10*swing;farY=-8-6*swing;
        }else if(frame>=24){
            // Sword wind-up, sweep, follow-through, guard, counter, recoil and collapse.
            int n=frame-24;
            hip=new float[]{-23,-22,-21,-20,-19,-20,-21,-23,-20,-20,-21,-22,-22,-19,-18,-14,-10,-9}[n];
            lean=new float[]{-9,-15,5,21,29,30,19,7,13,16,23,12,-24,-14,8,32,55,71}[n];
            hx=new float[]{-12,-15,6,21,29,25,18,10,16,17,23,19,-9,-13,6,13,20,23}[n];
            hy=new float[]{-18,-25,-31,-24,-10,-1,1,0,-7,-8,-10,-9,-1,0,3,4,5,5}[n];
            angle=new float[]{-121,-135,-80,-34,3,29,32,25,-72,-77,-36,-60,145,163,27,13,4,1}[n];
            elbow=(hx-9)*.55f;
            drop=n<8?2:n<12?8:-5;
            len=n<8?40:30;
            near=new float[]{-5,hip+9,-13,-5,0};
            far=new float[]{12,hip+6,9,-5,0};
            farX=n<4?14:-9; farY=-5;
            if(n>=14){
                near=new float[]{-1,-5,-12,-5,0};far=new float[]{12,-5,5,-5,0};
                farX=16;farY=-hip-5;
            }
        }else{
            int n=frame-12;
            hip=new float[]{-20,-15,-26,-24,-22,-24,-25,-15,-18,-22,-19,-20,-22}[n];
            lean=new float[]{18,38,19,30,33,15,6,48,33,11,58,63,45}[n];
            drop=new float[]{5,-3,25,29,16,-13,-24,-24,-12,5,1,-2,5}[n];
            len=n>=10?46:29;
            hx=-14;hy=-2;angle=160;elbow=-6;farX=18;farY=-10;
            if(n==0||n==1||n>=7 && n<=9){
                near=new float[]{0,hip+9,-12,-5,9};far=new float[]{14,hip+5,9,-5,0};
                if(n==7||n==8){farX=23;farY=-hip-4;angle=178;}
            }else if(n>=10){
                near=new float[]{-6,-13,-18,-9,33};far=new float[]{11,-15,2,-7,18};
                hx=-9;hy=-1;angle=178;farX=26;farY=-6;
            }else{
                near=new float[]{0,hip+10,-11,hip+14,54};far=new float[]{13,hip+2,10,hip+13,23};
                if(n==2)near=new float[]{-5,-15,-13,-6,39};
                if(n==5||n==6){far=new float[]{11,-13,11,-4,18};near=new float[]{-2,-12,-10,-9,47};farY=-14;}
            }
        }
        if(hammer){
            if(frame<4){lean=-5;hx=10;hy=3;angle=-24+3*(float)Math.Cos(phase);}
            else if(frame<12){hx=-9-3*(float)Math.Cos(phase);hy=-6+1.5f*(float)Math.Sin(phase*2);angle=175+6*(float)Math.Sin(phase);lean-=9;}
            else if(frame<24){angle=frame<17?151:177;hy-=4;hx=-10;}
            else if(frame<32){
                int i=frame-24;
                hx=new float[]{-9,-16,-9,11,23,22,16,10}[i];
                hy=new float[]{-13,-20,-27,-29,-17,-7,-4,0}[i];
                angle=new float[]{-146,-142,-115,-65,-15,18,13,-9}[i];
                lean=new float[]{-12,-23,-16,13,35,41,26,4}[i];
                elbow=(hx-9)*.55f;
                hip+=i==5?3:0;
            }else if(frame<36){hx=18;angle=frame<34?-67:-39;}
            else {angle=frame<38?164:-17;hy-=6;}
        }
        if(extra>=0){
            // Anticipation, overhead lift, acceleration, contact, follow-through and recovery.
            float[,] arcs=hammer?new float[,]{
                {-14,-18,-149,-19,-22},{-15,-25,-131,-24,-22},{1,-30,-91,-4,-21},
                {19,-24,-41,26,-20},{24,-11,4,40,-18},{12,-2,1,14,-22}
            }:new float[,]{
                {-15,-22,-130,-14,-23},{-6,-31,-106,-7,-22},{15,-29,-57,14,-21},
                {27,-18,-14,26,-19},{28,-5,17,31,-19},{14,1,29,12,-22}
            };
            hx=arcs[extra,0];hy=arcs[extra,1];angle=arcs[extra,2];
            lean=arcs[extra,3];hip=arcs[extra,4];elbow=(hx-9)*.55f;
        }
        if(frame>=24 && frame<32){
            float sweep=frame-24+(extra>=0?.5f:0);
            phase=sweep*.74f;
            drop=7-14*(float)Math.Sin(sweep*.45f);
            if(hammer && sweep<3)drop+=7;
            len=33+11*(float)Math.Sin(sweep*.45f);
            near[0]=-7+lean*.16f;near[1]=hip+8;
            far[0]=11+lean*.15f;far[1]=hip+6;
        }
        if(hammer && follow>=0){
            // The second swing comes down vertically, then settles into the floor.
            float[,] keys={
                {9,-8,-24,6,-22},{0,-21,-70,0,-23},{-9,-27,-115,-16,-23},
                {6,-30,-80,4,-21},{22,-17,-16,32,-20},{24,-5,14,43,-17},
                {20,-4,11,33,-18},{12,-2,-4,11,-21}
            };
            hx=keys[follow,0];hy=keys[follow,1];angle=keys[follow,2];
            lean=keys[follow,3];hip=keys[follow,4];
        }else if(follow>=0){
            // Rising backhand, then a planted lunge with a longer recovery.
            float[,] keys={
                {10,1,31,12,-22},{16,0,42,20,-19},{22,-4,33,26,-18},
                {28,-9,14,31,-19},{28,-17,-14,25,-21},{21,-26,-48,16,-23},
                {9,-30,-85,5,-24},{-6,-25,-118,-8,-23},
                {-9,-18,-140,-12,-22},{-14,-10,-172,-20,-20},{-5,-6,-32,-9,-19},
                {22,-12,-11,29,-19},{31,-10,0,38,-17},{30,-9,4,37,-17},
                {19,-6,14,24,-20},{9,-1,24,9,-22}
            };
            hx=keys[follow,0];hy=keys[follow,1];angle=keys[follow,2];
            lean=keys[follow,3];hip=keys[follow,4];
            near[0]=-6+lean*.16f;near[1]=hip+8;
            far[0]=10+lean*.14f;far[1]=hip+5;
            farX=follow<6?-10:follow<11?12:-12;
            drop=follow<8?6-2*follow:-6+(follow-8)*1.8f;
        }
        if(impact>=0){
            // Drop with the point down, compress at contact and push back to standing.
            float u=Math.Max(0,impact-1)/6f;
            lean=Mix(42,3,u);hip=Mix(-17,-24,u);
            hx=Mix(16,8,u);hy=Mix(-6,0,u);angle=Mix(hammer?9:39,hammer?-20:25,u);
            drop=Mix(-12,9,u);len=34;
            near=new float[]{-2,hip+7,-12,-5,0};
            far=new float[]{14,hip+4,9,-5,0};
            if(impact==0){
                hip=-33;lean=17;hx=12;hy=-6;angle=hammer?80:88;drop=-32;len=25;
                near=new float[]{-4,-24,-14,-19,51};
                far=new float[]{11,-24,3,-15,24};
            }
        }
        float dx=(float)Math.Sin(lean*Math.PI/180);
        float dy=(float)Math.Cos(lean*Math.PI/180);
        float neckX=19*dx-6, neckY=hip-19*dy;
        float shoulderX=14*dx,shoulderY=hip-14*dy;
        Ribbon(neckX,neckY+2,len-4,drop+8,phase+1,false);
        Ribbon(neckX,neckY,len,drop,phase,true);
        Leg(hip,far[0],far[1],far[2],far[3],far[4],false);
        if(!hammer || frame<24 || frame>=36)Arm(shoulderX+2,shoulderY,(shoulderX+farX)/2+3,(shoulderY+hip+farY)/2+5,farX,hip+farY,false);
        Leg(hip,near[0],near[1],near[2],near[3],near[4],true);
        var saved=g.Save();
        g.TranslateTransform(0,hip);g.RotateTransform(lean);
        Body(lean,frame==3);
        g.Restore(saved);
        if(hammer)Thunderfall(hx,hip+hy,angle);else Sword(hx,hip+hy,angle);
        if(hammer && frame>=24 && frame<36){
            // The off hand steadies the haft just below the head.
            double r=angle*Math.PI/180;
            float gripX=hx+9*(float)Math.Cos(r),gripY=hip+hy+9*(float)Math.Sin(r);
            Arm(shoulderX+2,shoulderY,(gripX+shoulderX)*.5f+3,(gripY+shoulderY)*.5f+4,gripX,gripY,false);
        }
        float elbowY=hip-6+(frame>=24 && hy<-12 ? hy*.5f : 0);
        if(frame>=24 && frame<32){
            elbow=(hx+shoulderX-3)*.5f-3;
            elbowY=(hip+hy+shoulderY)*.5f+6;
        }
        Arm(shoulderX-3,shoulderY+3,elbow,elbowY,hx,hip+hy,true);
    }
    static void Preview(){
        int[] swing={24,50,25,51,26,52,27,53,28,54,29,30,55,31};
        using(var image=new Bitmap(1440,620))
        using(g=Graphics.FromImage(image)){
            g.SmoothingMode=SmoothingMode.AntiAlias;
            for(int row=0;row<4;row++){
                hammer=row%2==1;
                using(var bg=Image.FromFile(hammer?"Pump.png":"Courtyard.png"))
                    g.DrawImage(bg,new Rectangle(0,row*155,1440,155),0,bg.Height/2,bg.Width,bg.Height/5,GraphicsUnit.Pixel);
                for(int i=0;i<(row<2?16:swing.Length);i++){
                    var state=g.Save();
                    g.TranslateTransform(54+i*(row<2?89:101),row*155+135);
                    g.ScaleTransform(1.28f,1.28f);
                    DrawPose(row<2?(i%2==0?4:42)+i/2:swing[i]);
                    g.Restore(state);
                }
            }
            image.Save("../../build/motion.png",ImageFormat.Png);
        }
    }
    static void Main(string[] args){
        hammer=Array.IndexOf(args,"--hammer")>=0;
        if(Array.IndexOf(args,"--preview")>=0){
            Preview();return;
        }
        int rows=hammer?9:10;
        float scale=3; // Keep each sheet below 4096 pixels.
        using(var sheet=new Bitmap((int)(128*8*scale),(int)(128*rows*scale)))
        using(g=Graphics.FromImage(sheet)){
            g.SmoothingMode=SmoothingMode.AntiAlias;
            for(int i=0;i<8*rows;i++){
                g.ResetTransform();
                g.ScaleTransform(scale,scale);
                g.TranslateTransform(i%8*128+64,i/8*128+100);
                DrawPose(i);
            }
            sheet.Save(hammer?"Hammer.png":"Master.png",ImageFormat.Png);
        }
    }
}

