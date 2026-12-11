# Prints COUNT random "values|ops" lines for the fuzz test.
BEGIN {
	srand(SEED);
	split("sa sb ss pa pb ra rb rr rra rrb rrr", name, " ");
	for (c = 0; c < COUNT; c++) {
		n = 2 + int(rand() * 12);
		line = "";
		for (i = 0; i < n; i++)
			line = line (i ? " " : "") (i * 7 - 20);
		line = line "|";
		len = int(rand() * 60);
		for (i = 0; i < len; i++)
			line = line (i ? " " : "") name[1 + int(rand() * 11)];
		print line;
	}
}
