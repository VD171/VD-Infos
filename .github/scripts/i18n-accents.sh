#!/bin/sh
# ======================================================================
#  i18n-accents.sh :: catch ASCII-folded translations (an accented-Latin
#  language file whose diacritics were stripped by a sync or pipeline).
#
#  SPDX-License-Identifier: Apache-2.0
#  Licensed under the Apache License, Version 2.0; you may obtain a copy at
#  http://www.apache.org/licenses/LICENSE-2.0
#
#  Identity-neutral: this shared tool carries no account name, so it can be
#  vendored into any repository.
# ======================================================================
#
# i18n-accents, catch ASCII-FOLDED translations: an accented-Latin language file whose diacritics were
# stripped by a sync/processing pipeline (German with ue/ae instead of umlauts; es/fr/it WebUI jsons with
# near-zero accents). The content and the keys are all there, only the diacritics are gone, so a
# key-parity check passes clean while the translation is silently mangled. This closes that blind-spot:
# it measures the DENSITY of non-ASCII characters and flags a substantial accented-Latin file that carries
# suspiciously few.
#
# Scans the given dir(s) recursively for two kinds of translation file:
#   - *.json lang files whose stem is a language code (webroot/lang/<code>.json, locales/<code>.json, ...)
#   - *.md doc translations under a <code>/ dir, or named README.<code>.md / <code>-*.md
# The language code comes from the path/name. Only ACCENTED-LATIN languages are checked, the ones that
# reliably carry diacritics in any substantial text: es fr it pt de cs pl sv tr vi ro hu hr sk. Near-ASCII
# Latin langs (en nl id) and NON-Latin scripts (ar fa hi ja ko th zh ru uk ...) are recognized as
# translations but NOT accent-checked: they are empty-or-present, a different failure that would
# false-positive here.
#
# Heuristic (deliberately CONSERVATIVE, only a CLEAR fold flags, never merely low-accent content):
#   - A file is JUDGED only when it has SUBSTANTIAL content (> CONTENT_FLOOR non-whitespace chars OR
#     > KEYS_FLOOR json keys); a tiny file is skipped (cannot tell).
#   - A judged file is FLAGGED as folded when its non-ASCII byte count is below ABS_ACCENT_FLOOR (a clean
#     fold leaves ~0), OR its non-ASCII density is below RATIO_PERMILLE per-mille (catches a large folded
#     file that kept a couple of stray non-ASCII bytes). The leanest real accented-Latin file in the fleet
#     (Italian) sits several times above the ratio floor, so genuinely-accented files pass.
#
# Usage: i18n-accents.sh <dir> [<dir>...]
# Exit: 0 all checked files retain diacritics (or nothing to check), 1 folding detected, 2 bad usage.
set -u

# --- floors (tuned against real translated trees) ---
CONTENT_FLOOR=400   # min non-whitespace chars to judge a file at all
KEYS_FLOOR=15       # ...or this many json keys (a lang json with many short values is still substantial)
ABS_ACCENT_FLOOR=3  # a substantial file with fewer non-ASCII bytes than this is a clean fold
RATIO_PERMILLE=1    # ...or density below 1 per-mille, counted without the switcher line; the leanest real file (it) sits just above

# accented-Latin langs that reliably carry diacritics -> CHECKED
CHECKED=" es fr it pt de cs pl sv tr vi ro hu hr sk "
# recognized as translations but NOT accent-checked (near-ASCII Latin + non-Latin scripts)
EXCLUDED=" en nl id ar fa hi ja ko th zh ru uk be bg el he kk mk sr sl et lv lt fi da nb no "

in_checked()  { case "$CHECKED" in *" $1 "*) return 0 ;; *) return 1 ;; esac; }
is_known()    { case "$CHECKED$EXCLUDED" in *" $1 "*) return 0 ;; *) return 1 ;; esac; }

# base_code <tag> -> the tag without its region/script suffix; any other suffix is left alone, so a name
# such as "it-notes" never becomes a language.
base_code() {
	case "$1" in
	b+*) _bc=${1#b+}; printf '%s' "${_bc%%+*}" ;;
	*[-_][A-Z][A-Z]|*-r[A-Z][A-Z]|*[-_][a-z][a-z]|*[-_][0-9][0-9][0-9]|*[-_]Latn|*[-_]Han[st]|*[-_]Cyrl)
		_bc=${1%[-_]*}; printf '%s' "$_bc" ;;
	*) printf '%s' "$1" ;;
	esac
}

# Words that are misspelled without their diacritics. Left out on purpose: folded forms that are words of
# the same language (es "esta", de "wahlen", vi "cua") or of English ("version"), since those prove nothing. A leading "=" matches the lowercase spelling only.
lexicon() {
	case "$1" in
	es) echo "configuracion instalacion tambien sesion contrasena contrasenas restauracion documentacion codigo codigos conexion ejecucion actualizacion aplicacion telefono aqui traves compilacion pestana pestanas accion arbol modulo modulos verificacion proximo proxima guia tamano boveda pequeno pequena funcion comprobacion almacen automaticamente automatico automatica seccion edicion operacion exportacion importacion demas ademas transaccion raiz estandar compresion boton direccion informacion recuperacion opcion depuracion despues segun algun ningun estan todavia metodo metodos rapido rapida facil categoria minimo maximo jamas grafico anadir anade diseno senal sincronizacion rotacion resolucion autenticacion atestacion proteccion descripcion atencion correccion contribucion explicacion razon ultimos lineas paginas numeros unicamente unico unica unicos asi mas linea leidos auditoria instantanea estatico canonico intentalo falsificacion peticion automaticas" ;;
	fr) echo "systeme systemes etre deja apres parametre parametres redemarrage demarrage redemarrer redemarrez cle cles securite reglage reglages verifie verifiez telecharger telechargement deverrouillage integrite necessaire necessaires probleme problemes numero bibliotheque methode methodes donnees etat generee derniere premiere tres meme memes hote ecran ecrit ecrire echec echoue requete reponse resultat resultats plutot facon activite propriete proprietes modele operateur interieur privee desactive desactiver recuperer creer caracteres acces succes memoire etape etapes etiquettes reseau defaut arriere entierement reessayer reessayez verite developpeur chiffree integre verificateur ete telecharge detache controle reecrit recente identite installee recupere ecrite banniere ecosysteme reellement chaine chaines" ;;
	it) echo "cosi puo piu perche cioe gia modalita proprieta attivita funzionalita integrita identita finche poiche verita compatibilita capacita disponibilita comunita affinche percio citta qualita quantita possibilita priorita visibilita verra potra dovra liberta novita responsabilita portabilita profondita anziche fedelta velocita =cio" ;;
	pt) echo "nao voce voces sao entao padrao padroes versao versoes instalacao configuracao configuracoes tambem restauracao usuario usuarios documentacao codigo codigos seguranca apos atualizacao atualizacoes correcao correcoes binario binarios execucao possivel conteudo acao acoes diretorio estao nivel modulo modulos repositorio conexao sessao sessoes botao permissao permissoes confianca servico servicos compilacao relatorio mudanca mudancas distribuido secao licenca edicao operacao necessario necessaria espaco transacao saida reinicializacao opcao opcoes disponivel historico proprio propria proximo proxima rapido rapida metodo metodos verificacao funcao funcoes informacao informacoes traducao traducoes aplicacao contribuicao contribuicoes comentarios maquina atestacao exportacao recuperacao depuracao descricao protecao unico unica mantem arvore autenticacao canonico confiavel compativel legivel" ;;
	de) echo "fuer ueber gerat geraet geraete schlussel schluessel lauft laeuft konnen koennen mussen muessen zuruck zurueck loschen loeschen offnen oeffnen prufen pruefen gepruft geprueft prufung pruefung ausfuhren ausfuehren hinzufugen hinzufuegen verfugbar verfuegbar vollstandig vollstandige vollstaendig wahrend waehrend nachste nachsten naechste naechsten ungultig ungueltig gultig gueltig bestatigen bestaetigen unterstutzt unterstuetzt enthalt enthaelt andert aendern anderung anderungen aenderung aenderungen zusatzlich zusaetzlich standardmassig standardmaessig verschlusselt verschluesselt verschlusselung ubersetzung ubersetzungen uebersetzung uebersetzungen benotigt benoetigt fuhrt fuehrt tatsachlich dafur dafuer gegenuber geandert geaendert identitat identitaet integritat integritaet unabhangig oberflache loscht spater spaeter fruher frueher moglich moeglich ubersprungen zuruckgesetzt zurucksetzen =uber =fur gerats geraets ladt notig noetig uberschreibt binardatei binardateien offnet pruft bestatige wahle durfen duerfen erklart" ;;
	cs) echo "zarizeni takze ktere ktery ktera neni nastaveni kdyz klic uloziste ulozisti vychozi kazdy kazde kazda kazdou muze nemuze muzete zadny zadne zadna pri pred bezi vzdy misto prihlaseni opravneni obnoveni obnovi pripojeni spusteni vsechny aktualni zpet protoze vyzaduje rozhrani uzivatel uzivatele balicku balicek prosim nazev zaloh zaloha zalohy zalohu zalohovat slozka slozky slozku jeste spravne moznost moznosti dulezite vytvorit vytvorena zmena zmeny overeni cteni zapise sestaveni bezpecnostni systemova systemove presne oddelene volitelne nepodarilo otevrete napriklad nacist zrusit prubeh dokoncena dokonceno sifrovani sifrovane nastroj nastroje prispevky preklady vydani chovani prirucka spravci kazdeho vlozeny musi jeji klice stejne pristim uvnitr napric duvery vychozim" ;;
	pl) echo "sie urzadzenia urzadzeniu urzadzenie ktore ktory ktora ktorych ktorego dziala dzialaja moze moga pomoca jesli domyslnie domyslne kazda kazdy kazde kazdego kazdym zrodlo zrodla plikow juz mozna mozesz uzytkownika uzytkownik haslo hasla haslem sciezka sciezki rowniez wylacznie blad zostal zostala byc takze poniewaz bezpieczenstwa pamieci wartosc wartosci przywroc przywrocic wlaczone wylaczone polaczenie dolaczone jezyk narzedzia uslugi usluga wiadomosci wiecej wlasny wlasne wlasciwosci usunac zainstalowac odczytac sprawdz sprobuj otworz utworz uzyj uzywa miedzy dokladnie zadnych pakietow powloki przyklad sposob nastepnie nastepnym calosci tozsamosci pelny pelna ponizej powyzej zadnego obsluguje uzywaj przelacznik siec" ;;
	sv) echo "nar sakerhetskopia sakerhetskopian sakerhetskopior sakerhetskopiera sakerhetskopiering aterstallning aterstall aterstalla aven forst oppna oppnar oppnas valj valjer installningar behover nagot nagon nasta anvander anvandare anvanda anvand anvands maste ocksa fran hamta hamtar losenord tillstand sprak natverk natverket andringar sokvag korning kraver innehaller foljande medfoljande forsok fullstandig darfor varfor mojligt gor atgard granssnitt granssnittet behorigheter bekrafta tillganglig forblir haller sjalv fristaende forandras tillampa tillampas rattelser forbattringar foljer oversattningar utanfor jamfor stallet falt inbaddad lasa tillampar forsta behaller tjanst tjanster" ;;
	tr) echo "icin yalnizca varsayilan degil degildir yukleme yukle tarafindan acik ayni calisir calisan calistir icinde uzerinden uzerinde uzerine surum surumu guvenlik guvenli ozel uygulamanin uygulamasi uygulamayi uygulamalari kullanici kullanicinin yapilandirma olustur olusturulmus kucuk altinda basarisiz basarili islem guncelleme guncellemeler baslatma baslatin basla dosyasi dosyasini dosyalari degistir dogrulama cihazin cihazi cihazinizda lutfen diger kapali sifre sifreli hicbir boylece yuzden ayrica gecerli baglanti yonetici modulu modulun ayarlari disinda sekilde henuz nasil bagimsiz onlari kullanir kullanin yedegi degisiklik degisiklikler surec basina sey secin kalir dogrular bagli anahtari uygulanir gomulu baska canli bunlari ornegin gunlugu" ;;
	vi) echo "khong duoc nguoi nhung cac thiet truoc nguon quyen duong thuong truong chuyen dieu luu phien hien kiem tep hoac neu phai khoi khau nhap viec hoat giu thuc tiep thoai xac dich phuc rieng cuoi goc lieu muon" ;;
	ro) echo "daca fara asa aplicatie aplicatia aplicatii aplicatiei fisier fisierul fisiere fisierele setari setarile informatii optiuni optiunea actualizari inregistrare inainte instaleaza functie functia conditii catre dupa acelasi incarca restaureaza siguranta esti puteti insa cand" ;;
	hu) echo "alkalmazas alkalmazasok eszkoz eszkozon telepites beallitas beallitasok frissites fajl fajlok jelszo szukseges kovetkezo biztonsagi helyreallitas valtozas valtozasok nelkul kozott felhasznalo hasznalata letoltes torles engedely verzio mukodik elerheto inditas ujrainditas lehetoseg peldaul utan" ;;
	hr) echo "uredaj uredaja uredaju vec moze mozete azuriranje posluzitelj korisnicki pokrece koristenje ukljuceno iskljuceno pogreska greska sljedece takoder nece izbrisi vise jos zelite omoguceno mogucnost rjesenje" ;;
	sk) echo "moze mozete ktory ktora ktore ulozisko zaloha zalohy zalohu kazdy kazde ziadny ziadne pouzivatel pouzivatela pouzit aplikacia aplikacie subor subory kluc ked tiez vsetky predvolene zmenit instalacia aktualizacia moznost prilis restartovat" ;;
	esac
}

# folded_segments <file> <code> -> one "<where>TAB<word>TAB<text>" line per folded value/paragraph.
folded_segments() {
	case "$1" in *.md) _kind=md ;; *.xml) _kind=xml ;; *) _kind=str ;; esac
	LC_ALL=C awk -v kind="$_kind" -v code="$2" -v words="$(lexicon "$2")" '
	BEGIN { n = split(words, w, " "); for (i = 1; i <= n; i++) lex[w[i]] = 1 }
	# drop what is not prose: code spans, tags, link targets, urls, placeholders
	function clean(s) {
		gsub(/`[^`]*`/, " ", s); gsub(/<[^>]*>/, " ", s); gsub(/\]\([^)]*\)/, " ", s)
		gsub(/https?:[^ \t)]*/, " ", s); gsub(/\{[^}]*\}/, " ", s)
		return s
	}
	function judge(where, s,    m, i, j, k, tok, part, t) {
		s = clean(s)
		# every paragraph is read, accented or not: a file that lost only part of its diacritics still has
		# accents in most paragraphs
		gsub(/\342\200\231/, " ", s)
		m = split(s, tok, /[ \t\r\n\047]+/)
		for (i = 1; i <= m; i++) {
			t = tok[i]
			if (t ~ /^(-+[A-Za-z]|[#$@\/.~])/) continue      # a flag, anchor, variable or path
			if (t ~ /[\200-\377]/) continue                 # a word that carries a non-ASCII letter is not a folded one
			sub(/^[^A-Za-z]+/, "", t); sub(/[^A-Za-z]+$/, "", t)
			if (code == "tr" && t !~ /[a-z]/) continue        # Turkish capitals: I is the capital of the dotless i
			if (t !~ /^[A-Za-z]+(-[A-Za-z]+)*$/) continue
			k = split(t, part, "-")
			for (j = 1; j <= k; j++) if ((tolower(part[j]) in lex) || (("=" part[j]) in lex)) {
				gsub(/[ \t\r\n]+/, " ", s); sub(/^ /, "", s)
				print where "\t" part[j] "\t" substr(s, 1, 90); return
			}
		}
	}
	function flush() { if (para != "") judge("line " start, para); para = "" }

	kind == "str" {
		if ($0 ~ /^[ \t]*(\/\/|\/?\*)/) next
		rest = $0
		while (match(rest, /"([^"\\]|\\.)*"|\047([^\047\\]|\\.)*\047/)) {
			pre = substr(rest, 1, RSTART - 1); v = substr(rest, RSTART + 1, RLENGTH - 2)
			rest = substr(rest, RSTART + RLENGTH)
			if (rest ~ /^[ \t]*:/) { key = v; continue }
			if (match(pre, /[A-Za-z0-9_$]+[ \t]*:[ \t]*$/)) { key = substr(pre, RSTART); sub(/[ \t]*:[ \t]*$/, "", key) }
			if (v ~ /\\u(00[c-fC-F]|01|02|03|1[eE])/) continue   # an escaped accented letter
			gsub(/\\[nrt]/, " ", v); gsub(/\\/, "", v)
			judge((key != "" ? "key " key : "line " NR), v)
		}
		next
	}
	kind == "xml" { doc = doc $0 "\n"; next }
	# markdown
	incom { if (index($0, "-->")) incom = 0; next }
	/^[ \t>]*(```|~~~)/ { flush(); fence = !fence; next }
	fence { next }
	{
		line = $0; gsub(/<!--[^>]*-->/, " ", line)
		if (index(line, "<!--")) { flush(); incom = 1; next }
		if (line ~ /^[ \t>]*$/) { flush(); next }
		if (line ~ /^[ \t>]*(#|[-*+] |[0-9]+[.)] |\|)/) flush()
		if (para == "") start = NR
		para = para " " line
		if (line ~ /^[ \t>]*(#|\|)/) flush()
	}
	END {
		if (kind == "md") flush()
		if (kind != "xml") exit
		while ((p = index(doc, "<!--")) > 0) {
			q = index(substr(doc, p), "-->"); if (!q) break
			doc = substr(doc, 1, p - 1) substr(doc, p + q + 2)
		}
		while (match(doc, /<(string|item)[ >]/)) {
			doc = substr(doc, RSTART); p = index(doc, ">"); tag = substr(doc, 1, p)
			end = (tag ~ /^<item/) ? "</item>" : "</string>"
			doc = substr(doc, p + 1)
			if (tag ~ /\/>$/) continue
			q = index(doc, end); if (!q) break
			v = substr(doc, 1, q - 1); doc = substr(doc, q + length(end))
			if (match(tag, /name="[^"]*"/)) name = substr(tag, RSTART + 6, RLENGTH - 7)
			if (tag ~ /translatable="false"/ || v ~ /&#/) continue
			gsub(/\\[nrt]/, " ", v); gsub(/\\/, "", v)
			judge("key " name, v)
		}
	}' "$1"
}

# lang_code_of <path> -> prints the translation language code, or nothing if the file is not a recognized
# translation (filters update.json / module.prop / README.md / ARCHITECTURE.md ... which carry no code).
lang_code_of() {
	f=$1; base=${f##*/}
	case "$base" in
	*.json)
		# <code>.json whose stem is a known language code (update.json, package.json, ... are skipped)
		stem=$(base_code "${base%.json}")
		is_known "$stem" && printf '%s' "$stem"
		;;
	*.md)
		# 1) under a <code>/ directory: .../<code>/USER-GUIDE.md
		parent=${f%/*}; pdir=$(base_code "${parent##*/}")
		if is_known "$pdir"; then printf '%s' "$pdir"; return; fi
		stem=${base%.md}
		# 2) README.<code>.md / name.<code>.md  (last dot-segment is the code)
		case "$stem" in
		*.*) seg=$(base_code "${stem##*.}"); if is_known "$seg"; then printf '%s' "$seg"; return; fi ;;
		esac
		# 3) <code>-something.md  (prefix before the first dash)
		case "$stem" in
		*-*) pre=${stem%%-*}; if is_known "$pre"; then printf '%s' "$pre"; return; fi ;;
		esac
		;;
	*.js)
		# widget i18n: .../widget-i18n/<code>.js (window.WIDGET_I18N_<LANG>). Only inside an i18n dir, so code
		# .js (shell.js, scripts.js, ...) with non-language stems are skipped. pt-BR maps to pt for the check.
		parent=${f%/*}; pdir=${parent##*/}
		case "$pdir" in *i18n*) : ;; *) return ;; esac
		stem=${base%.js}
		if is_known "$stem"; then printf '%s' "$stem"; return; fi
		case "$stem" in
		*-*) pre=${stem%%-*}; if is_known "$pre"; then printf '%s' "$pre"; return; fi ;;
		esac
		;;
	strings*.xml)
		# Android res/values-<qualifier>/; a non-language qualifier (night, v31, land) is not known -> skipped
		parent=${f%/*}; pdir=${parent##*/}
		case "$pdir" in values-*) : ;; *) return ;; esac
		stem=$(base_code "${pdir#values-}")
		is_known "$stem" && printf '%s' "$stem"
		;;
	esac
}

# prose <file>: a .md without HTML comments, fenced and inline code, link addresses and lines of links; any other file as it is.
prose() {
	case "$1" in *.md) ;; *) cat "$1"; return ;; esac
	LC_ALL=C awk '
		incom { p = index($0, "-->"); if (!p) next; $0 = substr($0, p + 3); incom = 0 }
		/^[ \t>]*(```|~~~)/ { fence = !fence; next }
		fence { next }
		{
			while ((p = index($0, "<!--")) > 0) {
				q = index(substr($0, p), "-->")
				if (!q) { $0 = substr($0, 1, p - 1); incom = 1; break }
				$0 = substr($0, 1, p - 1) substr($0, p + q + 2)
			}
			l = $0; if (gsub(/\]\(/, "", l) >= 4) next      # a line of links (the language switcher)
			gsub(/`[^`]*`/, ""); gsub(/\]\([^)]*\)/, "]"); gsub(/https?:[^ \t)>]*/, ""); print
		}' "$1"
}

if [ "${1:-}" = "--self-test" ]; then
	# A substantial pt translation that lost its diacritics (accent-stripped "clean fold") must FAIL;
	# the same file WITH its accents must pass. Travels with the vendored copy into module CI.
	st=$(mktemp -d); mkdir -p "$st/ok/widget-i18n" "$st/ok/_tree-comments" "$st/bad" "$st/jsbad/widget-i18n"
	i=1; { echo '{'; while [ "$i" -le 20 ]; do printf '  "k%d": "configuração não removível, você está na pré-ação número %d",\n' "$i" "$i"; i=$((i+1)); done; echo '  "z": "fim"'; echo '}'; } > "$st/ok/pt.json"
	# a "_"-prefixed non-language subdir map: a sparse-accent it.json (1 non-ASCII, below the floor) that
	# WOULD false-fail if judged; the prune must skip it, so $st/ok still passes.
	i=1; { echo '{'; while [ "$i" -le 20 ]; do printf '  "k%d": "installazione, versione, configurazione, avvio numero %d",\n' "$i" "$i"; i=$((i+1)); done; echo '  "z": "modulo che è la radice"'; echo '}'; } > "$st/ok/_tree-comments/it.json"
	i=1; { echo '{'; while [ "$i" -le 20 ]; do printf '  "k%d": "configuracao nao removivel, voce esta na pre-acao numero %d",\n' "$i" "$i"; i=$((i+1)); done; echo '  "z": "fim"'; echo '}'; } > "$st/bad/pt.json"
	# widget-i18n .js coverage: an accented pt-BR.js (pt-BR -> pt) passes in ok/; a folded one FAILs in jsbad/.
	i=1; { printf 'window.WIDGET_I18N_PT_BR = {\n'; while [ "$i" -le 20 ]; do printf '  "k%d": "configuração não removível, você está na pré-ação número %d",\n' "$i" "$i"; i=$((i+1)); done; printf '  "z": "fim"\n};\n'; } > "$st/ok/widget-i18n/pt-BR.js"
	i=1; { printf 'window.WIDGET_I18N_PT_BR = {\n'; while [ "$i" -le 20 ]; do printf '  "k%d": "configuracao nao removivel, voce esta na pre-acao numero %d",\n' "$i" "$i"; i=$((i+1)); done; printf '  "z": "fim"\n};\n'; } > "$st/jsbad/widget-i18n/pt-BR.js"
	# one folded value or paragraph inside an otherwise accented file must FAIL in every format and in every
	# spelling of the language tag; the same trees without it must pass.
	_long=$(sed -n '2,21p' "$st/ok/pt.json")
	for _v in fine fold; do
		if [ "$_v" = fold ]; then _x='Copia de seguranca da configuracao'; else _x='Toque aqui para abrir a lista de aplicativos instalados'; fi
		mkdir -p "$st/$_v-json/lang" "$st/$_v-readme" "$st/$_v-docs/docs/pt-BR" "$st/$_v-res/res/values-pt-rBR" "$st/$_v-js/widget-i18n"
		printf '{\n%s\n  "x": "%s"\n}\n' "$_long" "$_x" > "$st/$_v-json/lang/pt-BR.json"
		printf '# Guia de instalação\n\n%s\n\nUse `configuracao` e <a href="#instalacao">este link</a>.\n\n%s\n' "$_long" "$_x" > "$st/$_v-readme/README.pt-BR.md"
		cp "$st/$_v-readme/README.pt-BR.md" "$st/$_v-docs/docs/pt-BR/GUIDE.md"
		printf '<resources>\n<string name="a">Não há versão</string>\n<string name="x">%s</string>\n</resources>\n' "$_x" > "$st/$_v-res/res/values-pt-rBR/strings.xml"
		printf 'window.W = {\n  a: "Não há versão",\n  x: "%s"\n};\n' "$_x" > "$st/$_v-js/widget-i18n/pt-BR.js"
	done
	# a paragraph that kept one accent and lost another, and a fully folded doc under a language switcher, FAIL;
	# an accented Polish word and a Turkish capital are not folded words
	mkdir -p "$st/part/docs/pt" "$st/nav/docs/it" "$st/legit/docs/pl" "$st/legit/docs/tr"
	printf '# Guia\n\n%s\n\nA instalação usa a configuracao padrão do módulo.\n' "$_long" > "$st/part/docs/pt/GUIDE.md"
	_sw='> [English](a.md) | [Português](b.md) | [Español](c.md) | [Français](d.md) | [Čeština](e.md) | [Türkçe](f.md) | [Tiếng Việt](g.md)'
	{ echo "$_sw"; echo; i=1; while [ "$i" -le 30 ]; do echo "Il modulo installa i file e riavvia il servizio quando serve, senza altre azioni numero $i."; echo; i=$((i+1)); done; } > "$st/nav/docs/it/GUIDE.md"
	printf '# Sieć\n\nSieć działa, a każda zmiana się zapisuje.\n' > "$st/legit/docs/pl/GUIDE.md"
	printf '# Yedek\n\nBu oturumlar için AYNI arka uç gerekir, başka bir şey değil.\n' > "$st/legit/docs/tr/GUIDE.md"
	_seg=""
	"$0" "$st/part" >/dev/null 2>&1 && _seg="$_seg partial-fold"
	"$0" "$st/nav" >/dev/null 2>&1 && _seg="$_seg folded-under-switcher"
	# a page of links with a long license comment and no word that takes an accent
	mkdir -p "$st/links/docs/de"
	{ echo '<!--'; i=1; while [ "$i" -le 30 ]; do echo "  Free software, see the license text line $i"; i=$((i+1)); done; echo '-->'; echo '# HMA'; i=1; while [ "$i" -le 12 ]; do echo "* Kanal $i: https://example.org/a/long/address/$i"; i=$((i+1)); done; } > "$st/links/docs/de/LINKS.md"
	"$0" "$st/links" >/dev/null 2>&1 || _seg="$_seg links-page"
	"$0" "$st/legit" >/dev/null 2>&1 || _seg="$_seg legit-words"
	for _k in json readme docs res js; do
		"$0" "$st/fine-$_k" >/dev/null 2>&1 || _seg="$_seg fine-$_k"
		"$0" "$st/fold-$_k" >/dev/null 2>&1 && _seg="$_seg fold-$_k"
	done
	"$0" "$st/ok"    >/dev/null 2>&1 && _ok=0 || _ok=$?
	"$0" "$st/bad"   >/dev/null 2>&1 && _bad=0 || _bad=$?
	"$0" "$st/jsbad" >/dev/null 2>&1 && _jsbad=0 || _jsbad=$?
	rm -rf "$st"
	if [ "${_ok:-9}" = 0 ] && [ "${_bad:-9}" = 1 ] && [ "${_jsbad:-9}" = 1 ] && [ -z "$_seg" ]; then
		echo "SELF-TEST OK: accented pt (.json) and pt-BR (.js widget) pass, accent-stripped .json and .js FAIL, _tree-comments sparse map skipped; one folded key/paragraph in an accented file FAILs in json, md, xml and js under pt-BR names, a legit unaccented sentence passes"; exit 0
	fi
	echo "SELF-TEST FAIL: accented=$_ok (want 0), stripped-json=$_bad (want 1), stripped-js=$_jsbad (want 1), wrong segment verdicts:${_seg:- none}"; exit 1
fi

[ "$#" -gt 0 ] || { echo "usage: i18n-accents.sh <dir> [<dir>...]" >&2; exit 2; }
for d; do [ -d "$d" ] || { echo "i18n-accents: not a directory: $d" >&2; exit 2; }; done

tmp=$(mktemp)
trap 'rm -f "$tmp"' EXIT INT TERM

flagged=0
segflagged=0
checked=0

# Collect candidate translation files from the actual filesystem, pruning vcs/build/dep dirs and the
# "_"-prefixed non-language doc subdirs (e.g. docs/_tree-comments/, tooling-source maps, not user-facing
# translations; the rendered docs/<lang>/FILE-STRUCTURE.md IS checked). A bare sparse-accent map like
# it.json would false-fail the floor; the "_" convention matches gen_wiki's _nonlang.
find "$@" \( -name .git -o -name build -o -name .gradle -o -name .cxx -o -name node_modules -o -name '_*' \) -prune \
	-o -type f \( -name '*.json' -o -name '*.md' -o -name '*.js' -o -name 'strings*.xml' \) -print 2>/dev/null | sort > "$tmp"

while IFS= read -r f; do
	[ -n "$f" ] || continue
	code=$(lang_code_of "$f")
	[ -n "$code" ] || continue        # not a recognized translation file
	in_checked "$code" || continue     # recognized but not accent-bearing (en/nl/id/non-Latin) -> skip

	segs=$(folded_segments "$f" "$code")
	if [ -n "$segs" ]; then
		_n=$(printf '%s\n' "$segs" | wc -l | tr -d ' ')
		printf '::error::i18n-accents: %s key(s)/paragraph(s) with a word that lost its diacritics in %s (lang=%s):\n' "$_n" "$f" "$code" >&2
		printf '%s\n' "$segs" | awk -F'\t' '{ printf "    %s: \"%s\" in: %s\n", $1, $2, $3 }' >&2
		segflagged=$((segflagged + _n))
	fi

	# metrics: non-whitespace content size, json key count, non-ASCII byte count
	# density is a property of the prose: the license comment, code and addresses of a page of links are not
	content=$(( $(prose "$f" | LC_ALL=C tr -d '[:space:]' | wc -c) ))
	# a line of links (the language switcher) carries the accents of every other language: it is not this file's prose
	nonascii=$(( $(prose "$f" | LC_ALL=C tr -d '\000-\177' | wc -c) ))
	keys=0
	case "$f" in *.json) keys=$(( $(grep -oE '"[^"]+"[[:space:]]*:' "$f" 2>/dev/null | wc -l) )) ;; esac

	# substantial? (otherwise a tiny file, can't judge, skip clean)
	if [ "$content" -le "$CONTENT_FLOOR" ] && [ "$keys" -le "$KEYS_FLOOR" ]; then
		continue
	fi
	checked=$((checked + 1))
	[ "$content" -gt 0 ] || continue

	permille=$(( nonascii * 1000 / content ))
	if [ "$nonascii" -lt "$ABS_ACCENT_FLOOR" ] || [ "$permille" -lt "$RATIO_PERMILLE" ]; then
		printf '::error::i18n-accents: ASCII-folded translation: %s (lang=%s, non-ASCII=%s, content=%s, density=%s per-mille), accented-Latin diacritics appear stripped\n' \
			"$f" "$code" "$nonascii" "$content" "$permille" >&2
		flagged=$((flagged + 1))
	fi
done < "$tmp"

if [ "$flagged" -gt 0 ] || [ "$segflagged" -gt 0 ]; then
	printf 'i18n-accents: FAIL, %d accented-Latin translation(s) look ASCII-folded and %d single key(s)/paragraph(s) lost every diacritic; re-sync from the un-folded source\n' "$flagged" "$segflagged" >&2
	exit 1
fi
printf 'i18n-accents: OK, %d accented-Latin translation(s) checked, all retain diacritics\n' "$checked"
exit 0
