package com.xz.reservance;

import java.lang.reflect.Method;

public class HookMain {

    public static void Hook_no_Back(Method origin,Method hook){
        dohook(origin,hook,null);
    }

    public static void Hook_Back(Method origin,Method hook,Method back){
        dohook(origin,hook,back);
    }


    private static native void dohook(Method origin,Method hook,Method back);

}
