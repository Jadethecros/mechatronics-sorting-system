import java.io.IOException;

public class Befehlsklasse {

     public static void LOGIK() {
          if (Fenster.Dgeduckt) {
               drive_right();
          } else if (Fenster.Agedruckt) {
               drive_left();
          } else if (Fenster.Wgeduckt) {
               drive_forward();
          } else if (Fenster.Sgeduckt) {
               drive_backward();
          } else {
               stop();
          }
     }


     public static void drive_forward() {
          try {
               Internet.out.write('w');
               Internet.out.flush();
          } catch (IOException e) {
               e.printStackTrace();
          }
     }

     public static void drive_backward() {
          try {


               Internet.out.write('s');
               Internet.out.flush();
          } catch (IOException e) {
               e.printStackTrace();
          }
     }

     public static void drive_left() {
          try {
               Internet.out.write('a');
               Internet.out.flush();
          } catch (IOException e) {
               e.printStackTrace();
          }
     }

     public static void drive_right() {
          try {
               Internet.out.write('d');
               Internet.out.flush();
          } catch (IOException e) {
               e.printStackTrace();
          }
     }

     public static void stop() {
          try {
               Internet.out.write('b');
               Internet.out.flush();
          } catch (IOException e) {
               e.printStackTrace();
          }
     }

     public static void sort() {
          try {
               Internet.out.write('1');
               Internet.out.flush();
          } catch (IOException e) {
               e.printStackTrace();
          }
     }

     public static void ZehnHz() {
          try {
               Internet.out.write('2');
               Internet.out.flush();
          } catch (IOException e) {
               e.printStackTrace();
          }
     }

     public static void greifen() {
          try {
               Internet.out.write('3');
               Internet.out.flush();

          }catch (IOException e) {
               e.printStackTrace();
          }

     }

     public static void LED() {
          try {
               Internet.out.write('4');
               Internet.out.flush();

          } catch (IOException e) {
               e.printStackTrace();
          }

     }

     public static void zitter() {
          try {
               Internet.out.write('5');
               Internet.out.flush();

          } catch (IOException e) {
               e.printStackTrace();
          }

     }





}