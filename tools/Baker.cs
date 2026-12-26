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
        var saved=g.Save();
        g.TranslateTransform(footX,footY);
        g.RotateTransform(angle);
        Shape(front?"553935":"302431",1.3f,-4,-3,3,-3,4,0,8,1,9,4,-4,4);
        Line(Ink,1.8f,-4,4,9,4);
        Line(front?Brass:"8D5530",1.4f,-3,-2,2,-2);
        Line("97704A",.9f,5,1,7,1.5f);
        g.Restore(saved);
    }
    static void Arm(float x,float y,float elbowX,float elbowY,float handX,float handY,bool near){
        var path=new float[]{x,y,elbowX,elbowY,handX,handY};
        Line(Ink,7.5f,path);
        Line(near?"B87042":"845234",5,path);
        Line(near?Coat:Dark,5.6f,x,y,elbowX,elbowY);
        Line(near?"F5CF8C":"B28A68",6,elbowX,elbowY,elbowX+.1f,elbowY+.3f);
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
        Line("FCFFF1",1.5f,28,-3,25,0,29,0,26,3);
        g.Restore(state);
    }
    static void Sword(float x,float y,float angle){
        var saved=g.Save();
        g.TranslateTransform(x,y);
        g.RotateTransform(angle);
        Shape("DBFFEA",1.35f,4,-2.6f,23,-2.2f,30,0,23,2.4f,4,2.5f);
        Shape("78C3B6",0,6,.1f,26,.2f,22,1.8f,6,2);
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
            float wave=(float)Math.Sin(6.4*t-phase)*t*4;
            float cy=y+drop*t+wave;
            float radius=(front?3.1f:2.2f)*(float)Math.Min(1,(1-t)*4);
            points[i]=new PointF(x-length*t,cy-radius);
            points[2*N-1-i]=new PointF(x-length*t,cy+radius);
        }
        using(var brush=new SolidBrush(C(front?Gold:Amber)))g.FillPolygon(brush,points);
        using(var pen=Outline(1.1f))g.DrawPolygon(pen,points);
        if(front)using(var pen=Outline(1,Sun))g.DrawLines(pen,new ArraySegment<PointF>(points,1,19).ToArray());
    }
    static void Body(float lean,bool blink){
        Shape(Dark,1.4f,-7,-20,2,-21,6,-17,8,-4,10,1,-8,2,-6,-7);
        Shape(Coat,1,-7,-19,0,-20,3,-13,4,-6,0,1,-10,3,-7,-7);
        Line("6379A5",1.2f,-6,-17,-2,-17,0,-14);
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
        Line(Sun,1,3,-9,3,-7);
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
        {11,-15,14,-5,-12},{6,-13,4,-5,0},{1,-14,-6,-5,4},{-6,-16,-17,-8,24},
        {-8,-14,-20,-16,55},{-6,-13,-16,-22,78},{5,-15,-7,-17,58},{12,-18,5,-11,16}
    };
    static float[] RunLeg(int n){
        var l=new float[5];
        for(int i=0;i<5;i++)l[i]=stride[n%8,i];
        return l;
    }
    static void DrawPose(int frame){
        float hip=-24, lean=3, phase=frame*1.57f, drop=11, len=31;
        float hx=3,hy=1,angle=31,elbow=-5,farX=9,farY=0;
        float[] near={-1,-14,-6,-5,0}, far={8,-14,6,-5,0};
        if(frame<4){
            hip+=(float)Math.Sin(phase);
            angle+=3*(float)Math.Cos(phase);
        }else if(frame<12){
            int n=frame-4;
            phase=n*.7854f;
            float swing=(float)Math.Cos(phase);
            hip=new float[]{-23,-21,-23,-25}[n%4];
            lean=30+3*(float)Math.Sin(phase*2);
            near=RunLeg(n);
            far=RunLeg(n+4);
            len=46;drop=-1;
            hx=-10-9*swing; hy=-2-5*swing*swing;
            angle=164+9*swing;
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
            else if(frame<12){hx=-10;hy=-6;angle=169+6*(float)Math.Sin(phase);lean-=7;}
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
        float dx=(float)Math.Sin(lean*Math.PI/180);
        float dy=(float)Math.Cos(lean*Math.PI/180);
        float neckX=19*dx-6, neckY=hip-19*dy;
        float shoulderX=14*dx,shoulderY=hip-14*dy;
        Ribbon(neckX,neckY+2,len-4,drop+8,phase+1,false);
        Ribbon(neckX,neckY,len,drop,phase,true);
        Leg(hip,far[0],far[1],far[2],far[3],far[4],false);
        Arm(shoulderX+2,shoulderY,(shoulderX+farX)/2+3,(shoulderY+hip+farY)/2+5,farX,hip+farY,false);
        Leg(hip,near[0],near[1],near[2],near[3],near[4],true);
        var saved=g.Save();
        g.TranslateTransform(0,hip);g.RotateTransform(lean);
        Body(lean,frame==3);
        g.Restore(saved);
        if(hammer)Thunderfall(hx,hip+hy,angle);else Sword(hx,hip+hy,angle);
        Arm(shoulderX-3,shoulderY+3,elbow,hip-6+(frame>=24 && hy<-12 ? hy*.5f : 0),hx,hip+hy,true);
    }
    static void Main(string[] args){
        hammer=Array.IndexOf(args,"--hammer")>=0;
        const int scale=4;
        using(var sheet=new Bitmap(128*6*scale,128*7*scale))
        using(g=Graphics.FromImage(sheet)){
            g.SmoothingMode=SmoothingMode.AntiAlias;
            for(int i=0;i<42;i++){
                g.ResetTransform();
                g.ScaleTransform(scale,scale);
                g.TranslateTransform(i%6*128+64,i/6*128+100);
                DrawPose(i);
            }
            sheet.Save(hammer?"Hammer.png":"Master.png",ImageFormat.Png);
        }
    }
}

