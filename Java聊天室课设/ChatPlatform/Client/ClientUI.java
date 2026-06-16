package ChatPlatform.Client;

import javax.swing.*;
import java.awt.BorderLayout;


import ChatPlatform.Client.Interface.UImsgHandle;

public class ClientUI 
{

    public ClientUI(){}

    public ClientUI(String ClientName)
    {
        this.ClientName = ClientName;
        InitChatUI();
    };

    private UImsgHandle Sender;
    public void setMsgSender(UImsgHandle Sender)
    {
        this.Sender = Sender;
    }

    private String ClientName;

    private JFrame ClientFrame;

    private JTextArea chatArea;
    private JScrollPane chatScroll;

    private JPanel bottomPanel;
    private JTextField inputField;
    private JButton sendButton;

    private JPanel userPanel;
    private DefaultListModel<String> userListModel = new DefaultListModel<>();
    private JList<String> userList;
    private JScrollPane userScroll;


    private void InitChatUI()
    {
        SwingUtilities.invokeLater
        (()->{

            this.ClientFrame = new JFrame("聊天室 用户:" + this.ClientName);
            this.ClientFrame.setSize(600, 500);                               // 设置窗口大小
            this.ClientFrame.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);  // 点击×销毁窗口 主线程继续进行
            this.ClientFrame.setLocationRelativeTo(null);                     // 居中显示


            //中央区域聊天记录显示区
            this.chatArea = new JTextArea();
            this.chatArea.setEditable(false);          // 只读，不能编辑
            this.chatArea.setLineWrap(true);            // 自动换行
            this.chatArea.setWrapStyleWord(true);       // 按单词换行
            // 将 JTextArea 放入滚动窗格，实现滚动条
            this.chatScroll = new JScrollPane(chatArea);
            this.ClientFrame.add(chatScroll, BorderLayout.CENTER);


            this.userPanel = new JPanel(new BorderLayout());
            userPanel.setBorder(BorderFactory.createTitledBorder("在线用户"));
            this.userList = new JList<>(userListModel);
            userList.setFixedCellWidth(100);  // 固定宽度
            this.userScroll = new JScrollPane(userList);
            userPanel.add(userScroll,BorderLayout.CENTER);
            this.ClientFrame.add(userPanel, BorderLayout.EAST);   // 右边



            //底部区域
            this.bottomPanel = new JPanel(new BorderLayout());
            this.inputField = new JTextField();      // 输入框
            this.sendButton = new JButton("发送");       // 发送按钮
            this.bottomPanel.add(inputField, BorderLayout.CENTER);
            this.bottomPanel.add(sendButton, BorderLayout.EAST);
            this.ClientFrame.add(bottomPanel, BorderLayout.SOUTH);

            //inputField.requestFocus();

            this.sendButton.addActionListener((e)->{

                String text = inputField.getText().trim();
                if (text.isEmpty()) return;

                //out.println(text);        // 发到服务器

                if(this.Sender != null)
                {
                    Sender.onSendMsg(text);
                }
                inputField.setText("");            
                //chatArea.append(text + "\n");

            });
            //最后让窗口可见
            this.ClientFrame.setVisible(true);
        });
    }

    public void ReceviveMsg(String msg)
    {
        SwingUtilities.invokeLater(()->this.chatArea.append(msg + "\n"));
    }

    public void SendMsg(String msg)
    {
        Sender.onSendMsg(msg);
    }

    public void RemoveUser(String username)
    {
        this.userListModel.removeElement(username);
    }

    public void AddUser(String username)
    {
        this.userListModel.addElement(username);
    }

    public void ClearUserdata()
    {
        this.userListModel.clear();
    }

    public String GetClientName()
    {
        return this.ClientName;
    }

    public JFrame GetClientFrame()
    {
        return this.ClientFrame;
    }

}
