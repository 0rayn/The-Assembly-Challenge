# The-Assembly-Challenge

Where the web magic happens in two langauge ✨

@@ Setup the server : 

We'll start by creating a new socket that will listen for incoming connections. 

But wait a minut ! what is a socket ??

    Socket :A socket is like a pipe—a memory buffer that allows processes to exchange data—but instead
    of connecting two processes on the same machine,a socket links a process on
    your computer to a process on a remote machine over a network.

Wait, why do we need this socket thing in the first place? What's it actually doing for us?
    
    Great question! Sockets enable client-server communication ,they create live connections
    for data exchange. Since web servers typically handle multiple clients, sockets allow all
    these simultaneous conversations to happen smoothly.

That looks great ,So how i can use sockets ?
    
    to do so ,we need a group of functions and syscall :
        
        >> int socket(int domain, int type, int protocol);
        socket() : creates an endpoint for communication and returns a file descriptor which is an integer.

            /!\ Two processes can communicate with each other only if their sockets are of the same type and
                in the same domain    

        >>

What is `domain` and `type` parameters for ?

    how about checking out this good resource :
        https://jameshfisher.com/2017/02/27/socket-types/



Now after creating the socket, now we need to bind the socket to a local address, so we can receive
connections.
