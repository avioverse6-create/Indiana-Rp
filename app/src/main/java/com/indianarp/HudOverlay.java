package com.indianarp;

import android.content.Context;
import android.graphics.Canvas;
import android.graphics.Paint;
import android.graphics.Path;
import android.graphics.Typeface;
import android.view.View;

final class HudOverlay extends View {
    private final Paint p = new Paint(Paint.ANTI_ALIAS_FLAG);
    HudOverlay(Context context) { super(context); setLayerType(View.LAYER_TYPE_SOFTWARE, null); setClickable(false); setFocusable(false); }

    private void text(Canvas c, String s, float x, float y, float size, int color, Paint.Align align) {
        p.setColor(color); p.setTextSize(size); p.setTypeface(Typeface.create("sans-serif-condensed", Typeface.BOLD)); p.setTextAlign(align); p.setStyle(Paint.Style.FILL); c.drawText(s,x,y,p);
    }
    private void stroke(Canvas c,float x1,float y1,float x2,float y2,float width,int color) {
        p.setColor(color);p.setStyle(Paint.Style.STROKE);p.setStrokeWidth(width);p.setStrokeCap(Paint.Cap.ROUND);c.drawLine(x1,y1,x2,y2,p);p.setStyle(Paint.Style.FILL);
    }
    @Override protected void onDraw(Canvas c) {
        super.onDraw(c);
        float w=getWidth(),h=getHeight(),s=Math.min(w,h);
        // Money counter in the upper-right, in the familiar GTA mobile HUD zone.
        text(c,"$1,250",w*.965f,h*.095f,s*.039f,0xff65e56c,Paint.Align.RIGHT);
        // Health and armour bars below the minimap.
        p.setStyle(Paint.Style.FILL);p.setColor(0xb9000000);c.drawRoundRect(w*.025f,h*.205f,w*.205f,h*.225f,6,6,p);
        p.setColor(0xffc93636);c.drawRoundRect(w*.028f,h*.208f,w*.165f,h*.222f,5,5,p);
        p.setColor(0xffaeb9c4);c.drawRoundRect(w*.025f,h*.232f,w*.205f,h*.249f,5,5,p);
        p.setColor(0xff63a8d7);c.drawRoundRect(w*.028f,h*.235f,w*.125f,h*.246f,4,4,p);
        // Punch/fist glyph in the lower-right action button.
        float fx=w*.89f,fy=h*.84f,r=s*.046f;
        p.setColor(0xfff3e7d4);p.setStyle(Paint.Style.FILL);
        c.drawRoundRect(fx-r*.55f,fy-r*.10f,fx+r*.58f,fy+r*.45f,r*.18f,r*.18f,p);
        for(int i=0;i<4;i++) c.drawRoundRect(fx-r*.53f+i*r*.28f,fy-r*.55f,fx-r*.30f+i*r*.28f,fy+r*.08f,r*.10f,r*.10f,p);
        // Jump arrow and sprint chevrons.
        float jx=w*.795f,jy=h*.72f;
        stroke(c,jx,jy+r*.50f,jx,jy-r*.48f,s*.009f,0xffffffff);
        stroke(c,jx,jy-r*.48f,jx-r*.28f,jy-r*.16f,s*.009f,0xffffffff);
        stroke(c,jx,jy-r*.48f,jx+r*.28f,jy-r*.16f,s*.009f,0xffffffff);
        float rx=w*.945f,ry=h*.70f;
        Path bolt=new Path();bolt.moveTo(rx+r*.12f,ry-r*.55f);bolt.lineTo(rx-r*.32f,ry+r*.02f);bolt.lineTo(rx-r*.02f,ry+r*.02f);bolt.lineTo(rx-r*.14f,ry+r*.52f);bolt.lineTo(rx+r*.34f,ry-r*.12f);bolt.lineTo(rx+r*.04f,ry-r*.12f);bolt.close();
        p.setColor(0xffffffff);c.drawPath(bolt,p);
        // Simple heading tick inside the circular minimap frame.
        float mx=w*.12f,my=h*.12f;
        stroke(c,mx,my+s*.035f,mx,my-s*.045f,s*.006f,0xffffffff);
        stroke(c,mx,my-s*.045f,mx-s*.018f,my-s*.018f,s*.006f,0xffffffff);
        stroke(c,mx,my-s*.045f,mx+s*.018f,my-s*.018f,s*.006f,0xffffffff);
        text(c,"N",mx,my-s*.058f,s*.018f,0xffffffff,Paint.Align.CENTER);
    }
}
