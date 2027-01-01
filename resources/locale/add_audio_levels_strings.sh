#!/bin/bash
#
# Adds the Audio Levels strings to every locale in this folder.
# An msgid that already exists in a .po file is skipped.
# No arguments. Log: add_audio_levels_strings.log in this folder.

DIR="$(cd "$(dirname "$0")" && pwd)"
LOG="$DIR/add_audio_levels_strings.log"
added=0
skipped=0
missing=0

printf '%-7s %-14s %s\n' "LANG" "MSGID" "RESULT" > "$LOG"

while IFS='|' read -r lang id str; do
    [ -z "$lang" ] && continue
    po="$DIR/$lang/emulationstation2.po"

    if [ ! -f "$po" ]; then
        result="no .po file"
        missing=$((missing + 1))
    elif grep -qxF "msgid \"$id\"" "$po"; then
        result="exists, skipped"
        skipped=$((skipped + 1))
    else
        printf '\n#:\nmsgid "%s"\nmsgstr "%s"\n' "$id" "$str" >> "$po"
        result="added"
        added=$((added + 1))
    fi

    printf '%-7s %-14s %s\n' "$lang" "$id" "$result" >> "$LOG"
done <<'EOF'
br|AUDIO LEVELS|NÍVEIS DE ÁUDIO
br|BASS|GRAVES
br|MID|MÉDIOS
br|TREBLE|AGUDOS
de|AUDIO LEVELS|KLANGREGELUNG
de|BASS|BÄSSE
de|MID|MITTEN
de|TREBLE|HÖHEN
el|AUDIO LEVELS|ΕΠΙΠΕΔΑ ΗΧΟΥ
el|BASS|ΜΠΑΣΑ
el|MID|ΜΕΣΑΙΑ
el|TREBLE|ΠΡΙΜΑ
es|AUDIO LEVELS|NIVELES DE AUDIO
es|BASS|GRAVES
es|MID|MEDIOS
es|TREBLE|AGUDOS
fr|AUDIO LEVELS|NIVEAUX AUDIO
fr|BASS|GRAVES
fr|MID|MÉDIUMS
fr|TREBLE|AIGUS
it|AUDIO LEVELS|LIVELLI AUDIO
it|BASS|BASSI
it|MID|MEDI
it|TREBLE|ALTI
ja|AUDIO LEVELS|オーディオレベル
ja|BASS|低音
ja|MID|中音
ja|TREBLE|高音
ko|AUDIO LEVELS|오디오 레벨
ko|BASS|저음
ko|MID|중음
ko|TREBLE|고음
pl|AUDIO LEVELS|POZIOMY DŹWIĘKU
pl|BASS|TONY NISKIE
pl|MID|TONY ŚREDNIE
pl|TREBLE|TONY WYSOKIE
pt|AUDIO LEVELS|NÍVEIS DE ÁUDIO
pt|BASS|GRAVES
pt|MID|MÉDIOS
pt|TREBLE|AGUDOS
ru|AUDIO LEVELS|УРОВНИ ЗВУКА
ru|BASS|НИЗКИЕ ЧАСТОТЫ
ru|MID|СРЕДНИЕ ЧАСТОТЫ
ru|TREBLE|ВЫСОКИЕ ЧАСТОТЫ
sv|AUDIO LEVELS|LJUDNIVÅER
sv|BASS|BAS
sv|MID|MELLANREGISTER
sv|TREBLE|DISKANT
tr|AUDIO LEVELS|SES DÜZEYLERİ
tr|BASS|BAS
tr|MID|ORTA
tr|TREBLE|TİZ
ua|AUDIO LEVELS|РІВНІ ЗВУКУ
ua|BASS|НИЗЬКІ ЧАСТОТИ
ua|MID|СЕРЕДНІ ЧАСТОТИ
ua|TREBLE|ВИСОКІ ЧАСТОТИ
uk|AUDIO LEVELS|РІВНІ ЗВУКУ
uk|BASS|НИЗЬКІ ЧАСТОТИ
uk|MID|СЕРЕДНІ ЧАСТОТИ
uk|TREBLE|ВИСОКІ ЧАСТОТИ
vi|AUDIO LEVELS|MỨC ÂM THANH
vi|BASS|ÂM TRẦM
vi|MID|ÂM TRUNG
vi|TREBLE|ÂM BỔNG
zh-CN|AUDIO LEVELS|音频电平
zh-CN|BASS|低音
zh-CN|MID|中音
zh-CN|TREBLE|高音
zh-TW|AUDIO LEVELS|音訊等級
zh-TW|BASS|低音
zh-TW|MID|中音
zh-TW|TREBLE|高音
EOF

printf '\nAdded: %d   Skipped: %d   Missing files: %d\n' "$added" "$skipped" "$missing" | tee -a "$LOG"