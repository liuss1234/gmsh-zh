export PATH=/ucrt64/bin:/usr/bin:$PATH
cd /c/Users/25832/Desktop/gmesh2/gmsh-git-build || exit 1
ldd ./gmsh.exe | awk '/=> \/ucrt64\/bin\// {print $3}' | sort -u > runtime_dlls.txt
copied=0
failed=0
: > dll_copy_errors.log
while IFS= read -r dll; do
  if cp -f "$dll" . 2>>dll_copy_errors.log; then
    copied=$((copied+1))
  else
    failed=$((failed+1))
  fi
done < runtime_dlls.txt
{
  echo "COPIED=$copied"
  echo "FAILED=$failed"
  echo "TOTAL=$(wc -l < runtime_dlls.txt)"
} > dll_copy.log
