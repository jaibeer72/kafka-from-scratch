#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <thread>
#include <csignal>
#include <vector>
#include <mutex>

// Task 1: Setup the socket, bind, and listen.
// Task 2: Implement the custom protocol parsing.
// Task 3: Implement the log (in-memory topics).

std::atomic<int> server_socket(-1);
std::atomic<int> client_socket(-1);

int PORT = 8080;


void handle_interrupt(int sig) {
    std::cout << "\n[Interrupt] Caught signal " << sig << " (Ctrl+C). Shutting down gracefully..." << std::endl;

    // Close the client socket if one is connected
    if (client_socket != -1) {
        close(client_socket);
        std::cout << "[Cleanup] Client connection closed." << std::endl;
    }

    // Close the main server socket
    if (server_socket != -1) {
        close(server_socket);
        std::cout << "[Cleanup] Server socket closed." << std::endl;
    }

    exit(0); // Terminate the program cleanly
}

int main() {
    // Register the signal handler for SIGINT (Ctrl+C)
    std::signal(SIGINT, handle_interrupt);

    // 2. Create the socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        std::cerr << "Failed to create socket." << std::endl;
        return 1;
    }

    // Pro-tip: Allow the port to be reused immediately after the program closes.
    // Otherwise, you get "Address already in use" errors while testing.
    int opt = 1;
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    // 3. Bind the socket to an IP and Port (Port 8080 here)
    sockaddr_in server_address{};
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY; // Listen on all available network interfaces
    server_address.sin_port = htons(PORT);       // Convert port number to network byte order


    if (bind(server_socket.load(), (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        std::cerr << "Bind failed." << std::endl;
        close(server_socket);
        return 1;
    }

    if (listen(server_socket, 3) < 0) {
        std::cerr << "Listen failed." << std::endl;
        close(server_socket);
        return 1;
    }

    std::cout << "Server is listening on port 8080... (Press Ctrl+C to stop)" << std::endl;

    sockaddr_in client_address{};
    socklen_t client_address_len = sizeof(client_address);

    client_socket = accept(server_socket, (struct sockaddr*)&client_address, &client_address_len);

    if (client_socket < 0) {
        std::cerr << "Failed to accept client." << std::endl;
    } else {
        std::cout << "Client successfully connected!" << std::endl;

      // Create a buffer to hold the incoming data
      char buffer[1024];

      while (true) {
        // Clear out the buffer before reading so old data doesn't bleed through
        memset(buffer, 0, sizeof(buffer));

        ssize_t bytes_received = recv(client_socket.load(), buffer, sizeof(buffer) - 1, 0);

        // Check what happened
        if (bytes_received > 0) {
          // We got data!
            std::cout << "Client says: " << buffer << std::endl;

            // 2. Prepare a message to send back
            const char* reply = "Server: I got your message!\n";

            // 3. Send the message back to the client
            send(client_socket.load(), reply, strlen(reply), 0);

        } else if (bytes_received == 0) {
          // 0 means the client gracefully closed the connection
          std::cout << "Client disconnected." << std::endl;
          break; // Exit the loop

        } else {
          // < 0 means an error occurred (or the connection dropped unexpectedly)
          std::cerr << "Error reading from client." << std::endl;
          break; // Exit the loop
        }
      }

      // Clean up the client socket when they leave
      close(client_socket.load());
      client_socket = -1;
    }

    return 0;
}
