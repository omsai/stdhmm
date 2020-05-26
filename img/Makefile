TARGET = logo.png

$(TARGET) : %.png : %.pdf
	convert $< $@

%.pdf : %.tex
	latexmk -pdf $<

.PHONY : clean
clean :
	latexmk -C
	rm -f $(TARGET)
