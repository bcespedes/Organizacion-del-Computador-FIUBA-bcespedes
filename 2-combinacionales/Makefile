MASTER := TallerLogica-Combinatorios-individual.circ
TRUTH := salida_catedra.txt
OUTPUT := output-entrega.txt
RUN_TEST := logisim-evolution --toplevel-circuit "verificador" -tty table


all: tester


$(OUTPUT): $(MASTER)
	$(RUN_TEST) $< > $@


tester: $(TRUTH) $(OUTPUT)

	@if diff -q $(TRUTH) $(OUTPUT) > /dev/null; then \
		echo "\n\nOK: La salida de los archivos $(TRUTH) y $(OUTPUT) coincide.\n\n"; \
		exit 0; \
	elif [ ! -f $(OUTPUT) ]; then \
		echo "\n\nERROR: no se encontró el archivo $(OUTPUT).\n\n"; \
		exit 2; \
	else \
		echo "\n\nERROR: La salida de los archivos $(TRUTH) y $(OUTPUT) no coincide\n"; \
		exit 1; \
	fi


clean:
	rm -rf $(OUTPUT)
