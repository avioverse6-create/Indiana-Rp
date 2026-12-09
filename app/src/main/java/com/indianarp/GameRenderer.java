package com.indianarp;
import android.content.Context;
import android.opengl.GLSurfaceView;
import javax.microedition.khronos.egl.EGLConfig;
import javax.microedition.khronos.opengles.GL10;
final class GameRenderer implements GLSurfaceView.Renderer {
 private final Context context;
 GameRenderer(Context context){this.context=context.getApplicationContext();}
 @Override public void onSurfaceCreated(GL10 gl,EGLConfig config){nativeInit(context.getAssets());}
 @Override public void onSurfaceChanged(GL10 gl,int w,int h){nativeResize(w,h);}
 @Override public void onDrawFrame(GL10 gl){nativeFrame();}
 private static native void nativeInit(android.content.res.AssetManager assets);
 private static native void nativeResize(int w,int h);
 private static native void nativeFrame();
}
