package com.indianarp;
import android.opengl.GLSurfaceView;
import javax.microedition.khronos.egl.EGLConfig;
import javax.microedition.khronos.opengles.GL10;
final class GameRenderer implements GLSurfaceView.Renderer {
 @Override public void onSurfaceCreated(GL10 gl,EGLConfig config){nativeInit();}
 @Override public void onSurfaceChanged(GL10 gl,int w,int h){nativeResize(w,h);}
 @Override public void onDrawFrame(GL10 gl){nativeFrame();}
 private static native void nativeInit(); private static native void nativeResize(int w,int h); private static native void nativeFrame();
}
