package com.indianarp;
import android.app.Activity;
import android.opengl.GLSurfaceView;
import android.os.Bundle;
import android.view.MotionEvent;
import android.view.View;\nimport android.widget.FrameLayout;
public final class MainActivity extends Activity {
 private GameView game;
 @Override public void onCreate(Bundle state) { super.onCreate(state); getWindow().getDecorView().setSystemUiVisibility(View.SYSTEM_UI_FLAG_FULLSCREEN|View.SYSTEM_UI_FLAG_HIDE_NAVIGATION|View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY|View.SYSTEM_UI_FLAG_LAYOUT_STABLE|View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION|View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN); game=new GameView(); setContentView(game); }
 @Override protected void onPause(){super.onPause();if(game!=null)game.onPause();}
 @Override protected void onResume(){super.onResume();if(game!=null)game.onResume();}
 private final class GameView extends GLSurfaceView {
  GameView(){super(MainActivity.this);setEGLContextClientVersion(3);setPreserveEGLContextOnPause(true);setRenderer(new GameRenderer());setRenderMode(GLSurfaceView.RENDERMODE_CONTINUOUSLY);}
  @Override public boolean onTouchEvent(MotionEvent e){int a=e.getActionMasked(),i=e.getActionIndex(),id=e.getPointerId(i);float x=e.getX(i)/Math.max(1f,getWidth()),y=e.getY(i)/Math.max(1f,getHeight());if(a==MotionEvent.ACTION_DOWN||a==MotionEvent.ACTION_POINTER_DOWN)nativeTouch(id,x,y,1);else if(a==MotionEvent.ACTION_CANCEL)nativeTouch(-1,x,y,0);else if(a==MotionEvent.ACTION_UP||a==MotionEvent.ACTION_POINTER_UP)nativeTouch(id,x,y,0);else if(a==MotionEvent.ACTION_MOVE){for(int p=0;p<e.getPointerCount();p++)nativeTouch(e.getPointerId(p),e.getX(p)/Math.max(1f,getWidth()),e.getY(p)/Math.max(1f,getHeight()),2);}return true;}
 }
 private static native void nativeTouch(int id,float x,float y,int phase);
 static {System.loadLibrary("indianarp");}
}
