package com.xz.reservance;

import androidx.appcompat.app.AppCompatActivity;
import android.os.Bundle;
import android.util.Log;
import android.view.View;
import android.widget.Button;
import android.widget.TextView;
import android.widget.Toast;

import com.xz.reservance.databinding.ActivityMainBinding;

import java.lang.reflect.Method;

public class MainActivity extends AppCompatActivity {


    // Used to load the 'reservance' library on application startup.
    static {
        System.loadLibrary("demo");
    }
    public static void HookFun(String a,String b){
        //目标函数，不执行里面的代码
//        System.out.println(a);
//        System.out.println(b);
        System.out.println("JAVA层Hook生效，成功hook");
        backup("1","2");
    }
    public static void doWork1(String tag, String msg) {
        Log.i("YAHAF", "doWork1");
    }
    public static void backup(String tag, String msg) {
        Log.w("YAHFA", "Log.e() should not be here");
    }
    public void Mainhook() throws NoSuchMethodException {
        //通过反射获取methodId，传入so层去修改artmethod
//        Class logClass = Log.class;
//        Method origin_fun = logClass.getDeclaredMethod("i",String.class,String.class);
        Class hookClass = MainActivity.class;
        Method origin_fun = hookClass.getDeclaredMethod("doWork1",String.class, String.class);
        Method hook_fun = hookClass.getDeclaredMethod("HookFun", String.class, String.class);
        Method back_fun = hookClass.getDeclaredMethod("backup",String.class,String.class);
        //调用so层的 hook

//        HookMain.Hook_no_Back(origin_fun,hook_fun);
        HookMain.Hook_Back(origin_fun,hook_fun,back_fun);

    }
    private ActivityMainBinding binding;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);

        binding = ActivityMainBinding.inflate(getLayoutInflater());
        setContentView(binding.getRoot());

        // Example of a call to a native method
        TextView tv = binding.sampleText;
        tv.setText(stringFromJNI());
        Button button1 = findViewById(R.id.button1);
        button1.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                // 点击事件处理代码
                System.out.println(stringFromJNI());
            }
        });
        Button button2 = findViewById(R.id.button2);
        button2.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                // 点击事件处理代码
//                Log.i("YAHFA", "还没有被hook");
                doWork1("1","2");
                try {
                    Mainhook();
                } catch (NoSuchMethodException e) {
                    throw new RuntimeException(e);
                }
                Log.i("YAHFA","hook失效了，运行了");
                doWork1("1","2");

            }
        });
    }


    /**
     * A native method that is implemented by the 'reservance' native library,
     * which is packaged with this application.
     */
    public native String stringFromJNI();

    public native void dohook(Method origin_fn,Method hook_fn);

}