package com.indianarp;

import android.content.Context;
import android.graphics.Canvas;
import android.graphics.Paint;
import android.graphics.Path;
import android.graphics.RectF;
import android.graphics.Typeface;
import android.view.View;

final class HudOverlay extends View {
    private final Paint p = new Paint(Paint.ANTI_ALIAS_FLAG);
    private final RectF rect = new RectF();
    private final int black = 0xdd080b0c, white = 0xfff4f1e8, green = 0xff62c95c;
    HudOverlay(Context context) { super(context); setLayerType(View.LAYER_TYPE_SOFTWARE, null); setClickable(false); setFocusable(false); }

    private void fill(Canvas c,int color){p.setColor(color);p.setStyle(Paint.Style.FILL);}
    private void round(Canvas c,float l,float t,float r,float b,float radius,int color){
        fill(c,color);c.drawRoundRect(l,t,r,b,radius,radius,p);
    }
    private void text(Canvas c,String value,float x,float y,float size,int color,Paint.Align align,boolean outline){
        p.setTypeface(Typeface.create("sans-serif-condensed",Typeface.BOLD));p.setTextSize(size);p.setTextAlign(align);p.setStyle(Paint.Style.FILL);
        if(outline){p.setColor(0xff101010);p.setStyle(Paint.Style.STROKE);p.setStrokeWidth(Math.max(2,size*.10f));c.drawText(value,x,y,p);}
        p.setStyle(Paint.Style.FILL);p.setColor(color);c.drawText(value,x,y,p);
    }
    private void line(Canvas c,float x1,float y1,float x2,float y2,float width,int color){
        p.setColor(color);p.setStyle(Paint.Style.STROKE);p.setStrokeWidth(width);p.setStrokeCap(Paint.Cap.ROUND);c.drawLine(x1,y1,x2,y2,p);p.setStyle(Paint.Style.FILL);
    }
    private void ring(Canvas c,float x,float y,float r,float width,int color){
        p.setStyle(Paint.Style.STROKE);p.setStrokeWidth(width);p.setColor(color);c.drawCircle(x,y,r,p);p.setStyle(Paint.Style.FILL);
    }
    @Override protected void onDraw(Canvas c) {
        super.onDraw(c);
        float w=getWidth(),h=getHeight(),s=Math.min(w,h);
        // GTA-style top-right weapon, clock and cash block.
        float right=w*.975f, top=h*.045f;
        text(c,"12:00",right,top+s*.026f,s*.025f,white,Paint.Align.RIGHT,true);
        text(c,"$1,250",right,top+s*.073f,s*.041f,green,Paint.Align.RIGHT,true);
        // Weapon slot and simple fist silhouette.
        round(c,right-s*.105f,top+s*.083f,right-s*.012f,top+s*.175f,s*.012f,black);
        float wx=right-s*.058f,wy=top+s*.128f;
        round(c,wx-s*.024f,wy-s*.009f,wx+s*.025f,wy+s*.015f,s*.006f,0xffd9d4c8);
        for(int i=0;i<4;i++)round(c,wx-s*.021f+i*s*.011f,wy-s*.026f,wx-s*.012f+i*s*.011f,wy+s*.001f,s*.004f,0xffeee8dc);
        // Circular radar with dark bezel, green map field and cardinal ticks.
        float mx=w*.105f,my=h*.155f,rad=s*.095f;
        fill(c,0xe9000000);c.drawCircle(mx,my,rad+s*.009f,p);
        fill(c,0xff273b2c);c.drawCircle(mx,my,rad,p);
        ring(c,mx,my,rad,Math.max(2,s*.003f),0xffb5b7a9);
        line(c,mx-rad*.75f,my,mx+rad*.75f,my,s*.002f,0x557c9a72);
        line(c,mx,my-rad*.75f,mx,my+rad*.75f,s*.002f,0x557c9a72);
        // Radar player marker and north arrow.
        Path arrow=new Path();arrow.moveTo(mx,my-rad*.55f);arrow.lineTo(mx-rad*.16f,my-rad*.17f);arrow.lineTo(mx+rad*.16f,my-rad*.17f);arrow.close();
        fill(c,white);c.drawPath(arrow,p);fill(c,0xffe34235);c.drawCircle(mx,my,rad*.055f,p);
        text(c,"N",mx,my-rad*.67f,s*.017f,white,Paint.Align.CENTER,true);
        // Health and armour bars with GTA-like red/blue fills.
        float bx=mx-rad, by=my+rad+s*.012f, bw=rad*2, bh=s*.012f;
        round(c,bx,by,bx+bw,by+bh,s*.004f,0xd9000000);
        round(c,bx+s*.002f,by+s*.002f,bx+bw*.78f,by+bh-s*.002f,s*.003f,0xffd8443c);
        round(c,bx,by+bh+s*.006f,bx+bw,by+bh*2+s*.006f,s*.004f,0xd9000000);
        round(c,bx+s*.002f,by+bh+s*.008f,bx+bw*.58f,by+bh*2+s*.004f,s*.003f,0xff5d9bd0);
        // Left movement stick: translucent base and movable-looking central knob.
        float jx=w*.135f,jy=h*.79f,jr=s*.105f;
        fill(c,0x68000000);c.drawCircle(jx,jy,jr,p);ring(c,jx,jy,jr,s*.004f,0x99d5d5d5);
        fill(c,0x777e8588);c.drawCircle(jx,jy,jr*.52f,p);ring(c,jx,jy,jr*.52f,s*.003f,0x99eeeeee);
        fill(c,0x99c3c6c6);c.drawCircle(jx,jy,jr*.22f,p);
        // Right-side action buttons, with clear jump, sprint and punch symbols.
        float punchX=w*.89f,punchY=h*.80f,pr=s*.052f;
        fill(c,0xa9a51f1b);c.drawCircle(punchX,punchY,pr,p);ring(c,punchX,punchY,pr,s*.004f,0xffe7d9c8);
        // Fist icon
        round(c,punchX-pr*.48f,punchY-pr*.05f,punchX+pr*.48f,punchY+pr*.42f,pr*.12f,white);
        for(int i=0;i<4;i++)round(c,punchX-pr*.43f+i*pr*.22f,punchY-pr*.48f,punchX-pr*.25f+i*pr*.22f,punchY+pr*.12f,pr*.08f,white);
        float jumpX=w*.79f,jumpY=h*.66f;
        fill(c,0x9b80631c);c.drawCircle(jumpX,jumpY,pr*.78f,p);ring(c,jumpX,jumpY,pr*.78f,s*.003f,white);
        line(c,jumpX,jumpY+pr*.34f,jumpX,jumpY-pr*.30f,s*.008f,white);
        line(c,jumpX,jumpY-pr*.30f,jumpX-pr*.23f,jumpY-pr*.05f,s*.008f,white);
        line(c,jumpX,jumpY-pr*.30f,jumpX+pr*.23f,jumpY-pr*.05f,s*.008f,white);
        float sprintX=w*.96f,sprintY=h*.65f;
        fill(c,0x9b80631c);c.drawCircle(sprintX,sprintY,pr*.70f,p);
        Path bolt=new Path();bolt.moveTo(sprintX+pr*.12f,sprintY-pr*.43f);bolt.lineTo(sprintX-pr*.25f,sprintY+pr*.05f);bolt.lineTo(sprintX-pr*.02f,sprintY+pr*.05f);bolt.lineTo(sprintX-pr*.13f,sprintY+pr*.43f);bolt.lineTo(sprintX+pr*.27f,sprintY-pr*.10f);bolt.lineTo(sprintX+pr*.03f,sprintY-pr*.10f);bolt.close();fill(c,white);c.drawPath(bolt,p);
        text(c,"SPRINT",sprintX,sprintY+pr*1.25f,s*.012f,white,Paint.Align.CENTER,true);
    }
}
