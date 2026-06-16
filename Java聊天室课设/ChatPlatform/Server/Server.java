package ChatPlatform.Server;

import java.io.*;
import java.net.*;
import java.util.Scanner;
import java.util.concurrent.ConcurrentHashMap;

public class Server 
{
    //用户列表及其套接字发送码
    public static ConcurrentHashMap<String, PrintWriter> OnlineUsers = new ConcurrentHashMap<>();
    public static void main(String args[])
    {
        int Port = 8888;
        ServerSocket serverSocket = null;
        Scanner scanner = new Scanner(System.in);



        System.out.println("请输入使用的端口");
        String port = scanner.nextLine();
        Port = Integer.parseInt(port);
        try 
        {
            serverSocket = new ServerSocket(Port);
            System.out.printf("服务器启动:端口%d,等待连接...\n",Port);
            
            //启动服务器多线程收听
            Thread ClientHandleMultiThread = new Thread(new MultiThread(serverSocket));
            ClientHandleMultiThread.start();

            //服务器循环锁死防止关闭
            while(true)
            {

            }

            //serverSocket.close();
        }catch(IOException e)
            {
                System.out.println("服务器启动异常");
                e.printStackTrace();
            }finally
                {
                    scanner.close();
                    try{serverSocket.close();}catch(IOException e){}
                }

        
    }
    
    //服务端广播方法
    public static void broadcast(String message) 
    {
        for(PrintWriter writer : OnlineUsers.values()) 
        {
            writer.println(message);
            //System.out.println("成功发送");
        }
    }
    //客户端间私聊
    public static void privateMsg(String from, String to, String content) {
        PrintWriter target = OnlineUsers.get(to);
        if (target != null) {
            target.println("[用户] " + from + " 悄悄对你说: " + content);
        } else {
            PrintWriter sender = OnlineUsers.get(from);
            if (sender != null) {
                sender.println("[系统] 用户 '" + to + "' 不在线或已下线");
            }
        }
    }
    //服务端发送用户数据更新命令 广播形式 只有服务端可以发送无[]前缀的路由命令
    //广播更新某用户
    public static void addUserMsg(String username)
    {
        for(PrintWriter writer : OnlineUsers.values())
        {
            writer.println("/addUser " + username);
        }
    }
    //广播删除某用户
    public static void removeUserMsg(String username)
    {
        for(PrintWriter writer : OnlineUsers.values())
        {
            writer.println("/removeUser " + username);
        }
    }
    //想某用户发送所有在线用户
    public static void dumpUsersToMsg(PrintWriter target) 
    {
        target.println("/clearUserdata");
        for (String username : OnlineUsers.keySet()) 
        {
            target.println("/addUser " + username);
        }
    }


}
