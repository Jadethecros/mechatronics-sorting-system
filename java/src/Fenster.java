import javax.swing.*;
import java.awt.event.KeyAdapter;
import java.awt.event.KeyEvent;

public class Fenster extends JFrame {

     static boolean Wgeduckt = false;
     static boolean Agedruckt = false;
     static boolean Sgeduckt = false;
     static boolean Dgeduckt = false;


public Fenster() {
     setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
     setTitle("ElPablo und Mr Turtle");
     setSize(500,500);
     setVisible(true);
     JPanel panel = new JPanel();
     add(panel);
     panel.setLayout(null);




     addKeyListener(new KeyAdapter() {
          @Override
          public void keyPressed(KeyEvent e) {
               System.out.println("Taste gedrückt!");
               int taste = e.getKeyCode();



               if(taste == KeyEvent.VK_W){
                    Wgeduckt = true;
               }
               if(taste == KeyEvent.VK_S){
                    Sgeduckt = true;
               }
               if(taste == KeyEvent.VK_A){
                    Agedruckt = true;
               }
               if(taste == KeyEvent.VK_D){
                    Dgeduckt = true;
               }


                    Befehlsklasse.LOGIK();

          }

          @Override
          public void keyReleased(KeyEvent e) {
               int taste = e.getKeyCode();

               if(taste == KeyEvent.VK_W){
                    Wgeduckt = false;
               }
               if(taste == KeyEvent.VK_S){
                    Sgeduckt = false;
               }
               if(taste == KeyEvent.VK_A){
                    Agedruckt = false;
               }
               if(taste == KeyEvent.VK_D){
                    Dgeduckt = false;
               }
               if(taste == KeyEvent.VK_1){
                    Befehlsklasse.sort();

               }
               if(taste == KeyEvent.VK_2){
                    Befehlsklasse.ZehnHz();
               }

               if(taste == KeyEvent.VK_3){
                    Befehlsklasse.greifen();

               }
               if(taste == KeyEvent.VK_4){
                    Befehlsklasse.LED();

               }
               if(taste == KeyEvent.VK_5){
                    Befehlsklasse.LED();

               }
                    Befehlsklasse.LOGIK();
          }
     });

     setFocusable(true);
     setFocusTraversalKeysEnabled(false);

     SwingUtilities.invokeLater(() -> {
          requestFocusInWindow();
     });

}

}
