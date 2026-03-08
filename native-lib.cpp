#include <jni.h>
#include <android/log.h>

// Variável global que guarda a sensibilidade vinda do seu slider (0 a 360)
static float sensibilidadeY = 1.0f;

extern "C" {

    // Função que o seu Slider (HTML/Java) chama para atualizar o valor
    JNIEXPORT void JNICALL
    Java_com_seupacote_app_MainActivity_setSensibilidadeY(JNIEnv* env, jobject obj, jfloat valor) {
        // Cálculo de aceleração: 
        // Se o valor for 0, o fator é 1.0 (original).
        // Se for 360, ele aumenta a resposta em 4.6x.
        sensibilidadeY = 1.0f + (valor / 100.0f);
        
        __android_log_print(ANDROID_LOG_INFO, "SielzadaApp", "Sensibilidade Y definida para: %f", sensibilidadeY);
    }

    // Função que seria chamada no fluxo de processamento de toque (MotionEvent)
    JNIEXPORT jfloat JNICALL
    Java_com_seupacote_app_MainActivity_processarToqueY(JNIEnv* env, jobject obj, jfloat toqueBrutoY) {
        // Multiplica o input do usuário pelo fator que o slider definiu
        return toqueBrutoY * sensibilidadeY;
    }
}
