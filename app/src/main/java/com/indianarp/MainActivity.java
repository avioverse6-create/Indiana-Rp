package com.indianarp;

import android.app.Activity;
import android.opengl.GLSurfaceView;
import android.os.Bundle;
import android.view.MotionEvent;
import android.view.View;
import android.widget.FrameLayout;

public final class MainActivity extends Activity {
    private GameView game;

    @Override public void onCreate(Bundle state) {
        super.onCreate(state);
        getWindow().getDecorView().setSystemUiVisibility(
            View.SYSTEM_UI_FLAG_FULLSCREEN | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION |
            View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY | View.SYSTEM_UI_FLAG_LAYOUT_STABLE |
            View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN);

        FrameLayout root = new FrameLayout(this);
        game = new GameView();
        root.addView(game, new FrameLayout.LayoutParams(-1, -1));
        root.addView(new HudOverlay(this), new FrameLayout.LayoutParams(-1, -1));
        setContentView(root);
    }

    @Override protected void onPause() {
        if (game != null) game.onPause();
        super.onPause();
    }

    @Override protected void onResume() {
        super.onResume();
        if (game != null) game.onResume();
    }

    private final class GameView extends GLSurfaceView {
        GameView() {
            super(MainActivity.this);
            setEGLContextClientVersion(3);
            setPreserveEGLContextOnPause(true);
            setRenderer(new GameRenderer(MainActivity.this));
            setRenderMode(GLSurfaceView.RENDERMODE_CONTINUOUSLY);
        }

        @Override public boolean onTouchEvent(MotionEvent event) {
            final int action = event.getActionMasked();
            final int index = event.getActionIndex();
            if (action == MotionEvent.ACTION_CANCEL) {
                nativeTouch(-1, 0f, 0f, 0);
                return true;
            }
            if (action == MotionEvent.ACTION_DOWN || action == MotionEvent.ACTION_POINTER_DOWN ||
                action == MotionEvent.ACTION_UP || action == MotionEvent.ACTION_POINTER_UP) {
                final boolean down = action == MotionEvent.ACTION_DOWN ||
                                     action == MotionEvent.ACTION_POINTER_DOWN;
                final int pointerId = event.getPointerId(index);
                nativeTouch(pointerId, event.getX(index) / Math.max(1f, getWidth()),
                    event.getY(index) / Math.max(1f, getHeight()), down ? 1 : 0);
            } else if (action == MotionEvent.ACTION_MOVE) {
                for (int i = 0; i < event.getPointerCount(); i++) {
                    nativeTouch(event.getPointerId(i),
                        event.getX(i) / Math.max(1f, getWidth()),
                        event.getY(i) / Math.max(1f, getHeight()), 2);
                }
            }
            return true;
        }
    }

    private static native void nativeTouch(int id, float x, float y, int phase);
    static { System.loadLibrary("indianarp"); }
}
