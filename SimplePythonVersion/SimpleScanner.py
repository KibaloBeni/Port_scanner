import socket
import sys

def main () :
    """
        Mise en place du main qui se chargera de parcourir les ports dit well-known ports (1-1024) 
        et d'afficher les ports ouverts à travers une demande de connection TCP.
    """
    if len(sys.argv) != 2 :
        print("erreur d'argument !!\n exemple : python3 SimpleScanner.py 127.0.0.1")
        sys.exit(1)
    target = sys.argv[1]
    try:
        socket.inet_aton(target)
    except OSError:
        print("Adresse IP invalide (IPv4 attendue).")
        sys.exit(1)
    for port in range(1,1025):
        s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        s.settimeout(5)
        try:
            if s.connect_ex((target,port)) == 0 :
                print(f"Port {port} est ouvert")
            else :
                print(f"Port {port} non ouvert à la connexion")
        finally:
            s.close()

if __name__ == "__main__":
    main()
