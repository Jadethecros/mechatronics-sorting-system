import javax.swing.*;

public class main {

     public static void main(String[] args) {
          Internet.connect();
          SwingUtilities.invokeLater(() -> {
               new Fenster();
          });
     }
}
