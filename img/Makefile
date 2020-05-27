TARGET = logo.png
LATEXMK = latexmk -silent

$(TARGET) : %.png : %.pdf
	convert $< $@

%.pdf : %.tex
	$(LATEXMK) -pdf $<

.PHONY : clean
clean :
	$(LATEXMK) -C
	rm -f $(TARGET)
