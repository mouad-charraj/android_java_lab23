package com.example.jnidemo;

import androidx.appcompat.app.AppCompatActivity;

import android.graphics.Color;
import android.os.Bundle;
import android.widget.TextView;

public class MainActivity extends AppCompatActivity {

    public native boolean isDebugDetected();
    public native String helloFromJNI();
    public native int factorial(int n_mouad);

    static {
        System.loadLibrary("native-lib");
    }

    @Override
    protected void onCreate(Bundle savedInstanceState_mouad) {
        super.onCreate(savedInstanceState_mouad);
        setContentView(R.layout.activity_main);

        TextView tvStatus_mouad = findViewById(R.id.tvStatus_mouad);
        TextView tvHello_mouad = findViewById(R.id.tvHello_mouad);
        TextView tvFact_mouad = findViewById(R.id.tvFact_mouad);

        boolean suspiciousState_mouad = isDebugDetected();

        if (suspiciousState_mouad) {
            tvStatus_mouad.setText(R.string.status_suspicious_mouad);
            tvStatus_mouad.setTextColor(Color.RED);
            tvHello_mouad.setText(R.string.function_disabled_mouad);
            tvFact_mouad.setText(R.string.calcul_blocked_mouad);
        } else {
            tvStatus_mouad.setText(R.string.status_ok_mouad);
            tvStatus_mouad.setTextColor(Color.parseColor("#2E7D32"));
            tvHello_mouad.setText(helloFromJNI());

            int factorialResult_mouad = factorial(10);
            if (factorialResult_mouad >= 0) {
                tvFact_mouad.setText(getString(R.string.factorial_result_mouad, factorialResult_mouad));
            } else {
                tvFact_mouad.setText(R.string.factorial_error_mouad);
            }
        }
    }
}
