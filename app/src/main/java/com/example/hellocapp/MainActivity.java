package com.example.hellocapp;

import android.os.Bundle;
import android.widget.TextView;
import androidx.appcompat.app.AppCompatActivity;

public class MainActivity extends AppCompatActivity {

    static {
        System.loadLibrary("helloclib");
    }

    // Native functions
    public native String getMessageFromC();
    public native String getGameTitle();
    public native int getGameScore();
    public native int getGameLevel();
    public native String movePlayerAndCheck(int dx, int dy);

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_main);

        TextView sampleText = findViewById(R.id.sample_text);

        // Call C function
        String msg = getMessageFromC();
        String title = getGameTitle();
        int score = getGameScore();
        int level = getGameLevel();
        String result = movePlayerAndCheck(10, 0);

        String display = title + "\n" + msg + "\nScore: " + score + "  Level: " + level + "\nMove: " + result;
        sampleText.setText(display);
    }
}
