package ChatPlatform.Client.Interface;

public interface LoginCallback 
{
    boolean onLogin(String ip, int port, String username);
}
