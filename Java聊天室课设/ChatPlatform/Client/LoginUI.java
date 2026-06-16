package ChatPlatform.Client;

import javax.swing.*;
import java.awt.*;
import ChatPlatform.Client.Interface.LoginCallback;

public class LoginUI
{

    public LoginUI(LoginCallback callback)
    {
        this.callback = callback;


        SwingUtilities.invokeLater
        (()->{

            this.LoginFrame.setSize(350, 300);                               // 设置窗口大小
            this.LoginFrame.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);  // 点击×销毁窗口
            this.LoginFrame.setLocationRelativeTo(null);                     // 居中显示
            this.LoginFrame.setResizable(false);
            this.LoginFrame.setLayout(new BorderLayout(10, 10));
    
    
            //中央输入区
            JPanel inputPanel = new JPanel(new GridLayout(3, 2, 10, 10));
            inputPanel.setBorder(BorderFactory.createEmptyBorder(20, 20, 10, 20));
            
    
            inputPanel.add(new JLabel("服务器IP:"));
            ipField = new JTextField("127.0.0.1");
            inputPanel.add(ipField);
    
            inputPanel.add(new JLabel("端口:"));
            portField = new JTextField("8888");
            inputPanel.add(portField);
    
            inputPanel.add(new JLabel("用户名:"));
            nameField = new JTextField();
            inputPanel.add(nameField);
    
            this.LoginFrame.add(inputPanel, BorderLayout.CENTER);
    
    
            //底部
            JPanel bottomPanel = new JPanel(new BorderLayout(10, 10));
            bottomPanel.setBorder(BorderFactory.createEmptyBorder(0, 20, 20, 20));
    
            errorLabel = new JLabel(" ");
            errorLabel.setForeground(Color.RED);
            errorLabel.setHorizontalAlignment(SwingConstants.CENTER);
            bottomPanel.add(errorLabel, BorderLayout.NORTH);
    
            JButton connectBtn = new JButton("连接");
            connectBtn.setPreferredSize(new Dimension(100, 35));
            bottomPanel.add(connectBtn, BorderLayout.SOUTH);
    
            // 按钮事件
            connectBtn.addActionListener(e -> onConnectClick());
    
    
            this.LoginFrame.add(bottomPanel, BorderLayout.SOUTH);
            this.LoginFrame.setVisible(true);

        });

    }



    private JFrame LoginFrame = new JFrame("登录界面");
    private JTextField ipField;
    private JTextField portField;
    private JTextField nameField;
    
    private JLabel errorLabel;

    private LoginCallback callback;


    private void onConnectClick() 
    {
        String ip = ipField.getText();
        String portStr = portField.getText();
        String name = nameField.getText();

        if (ip.isEmpty() || portStr.isEmpty() || name.isEmpty()) 
        {
            this.errorLabel.setText("三项都必须填写");
            return;
        }

        int port;
        try 
        {
            port = Integer.parseInt(portStr);
        } catch (NumberFormatException e) 
            {
                this.errorLabel.setText("端口必须是数字");
                return;
            }

        this.ipField.setEnabled(false);
        this.nameField.setEnabled(false);
        this.portField.setEnabled(false);
        //setText在EDT中运行到的时候是再排入一个真正修改的请求 而不是立即修改 因此新建线程连接
        this.errorLabel.setText("正在连接...");

        new Thread(()->
        {

            boolean ok = callback.onLogin(ip, port, name);
            if (!ok) 
            {
                this.errorLabel.setText("地址错误或用户名已存在");
                this.ipField.setEnabled(true);
                this.nameField.setEnabled(true);
                this.portField.setEnabled(true);
            } else 
            {
                this.LoginFrame.dispose();  // 登录成功，关闭自己
            }
            

        }).start();
    }
    

}
