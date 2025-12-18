
CMP = gcc
FUNC = tetrisfunc
MAIN = tetris
EXEC = playtetris
INCL = gfx_mac_arm

$(EXEC): $(FUNC).o $(MAIN).o
	$(CMP) -I/opt/X11/include -L/opt/X11/lib $(FUNC).o $(MAIN).o $(INCL).o -lX11 -o $(EXEC)

$(FUNC).o: $(FUNC).c $(FUNC).h
	$(CMP) -I/opt/X11/include -c $(FUNC).c -o $(FUNC).o

$(MAIN).o: $(MAIN).c $(FUNC).h
	$(CMP) -I/opt/X11/include -c $(MAIN).c -o $(MAIN).o

clean:
	rm $(FUNC).o
	rm $(MAIN).o
	rm $(EXEC)

