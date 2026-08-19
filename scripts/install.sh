#!/usr/bin/env bash
set -e

# Viper4Linux-GUI Installation Script
PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_DIR="${PROJECT_DIR}/build"
BINARY="${BUILD_DIR}/V4L_Frontend"
TARGET="/usr/bin/viper-gui"

if [ "$EUID" -ne 0 ]; then
  echo "Error: Skrip ini membutuhkan akses root. Jalankan dengan: sudo ./scripts/install.sh"
  exit 1
fi

if [ ! -f "${BINARY}" ]; then
  echo "Binary belum ditemukan. Melakukan build terlebih dahulu..."
  su - "${SUDO_USER:-$USER}" -c "${PROJECT_DIR}/scripts/build.sh"
fi

echo "1. Membackup binary lama ke ${TARGET}.bak (jika ada)..."
if [ -f "${TARGET}" ]; then
  cp -f "${TARGET}" "${TARGET}.bak"
fi

echo "2. Memasang binary baru ke ${TARGET}..."
cp -f "${BINARY}" "${TARGET}"
chmod 755 "${TARGET}"

echo "3. Me-restart instance GUI lama..."
if [ -n "$SUDO_USER" ]; then
  su - "$SUDO_USER" -c "killall viper-gui 2>/dev/null || true"
  su - "$SUDO_USER" -c "nohup viper-gui --tray >/dev/null 2>&1 &" || true
else
  killall viper-gui 2>/dev/null || true
fi

echo ""
echo "=== Pemasangan Berhasil! ==="
echo "Viper4Linux-GUI versi baru telah aktif dan terpasang di ${TARGET}."
