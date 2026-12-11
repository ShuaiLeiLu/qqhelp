// rea decompile_all
// name: FUN_0040a814
// address: 0x40a814
// body: available
// range: 0x40a814-0x40acb4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0040a814(void)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  undefined1 auStack_2843c [1024];
  undefined1 auStack_2803c [30719];
  undefined1 auStack_2083d [2049];
  int aiStack_2003c [4096];
  int *piStack_1c03c;
  ushort *puStack_1c038;
  undefined4 *puStack_1c034;
  int iStack_1c030;
  int iStack_1c02c;
  int iStack_1c028;
  int iStack_1c024;
  int iStack_1c020;
  int iStack_1c01c;
  char cStack_1c016;
  char cStack_1c015;
  undefined1 *puStack_1c014;
  undefined4 *puStack_1c010;
  int iStack_1c00c;
  char cStack_1c007;
  char cStack_1c006;
  char cStack_1c005;
  undefined1 auStack_1c004 [2044];
  int aiStack_1b808 [26864];
  
  iVar3 = 0x28;
  do {
    iVar2 = iVar3;
    iVar3 = iVar2 + -1;
  } while (iVar3 != 0);
  cStack_1c006 = (char)iVar2;
  FUN_00403aac(auStack_1c004,0x1c000,0);
  FUN_00403aac(aiStack_2003c,0x4000,0);
  iStack_1c00c = 0;
  cStack_1c005 = '\x01';
  for (puStack_1c034 = DAT_007887d4; puStack_1c034 != &DAT_007887d0;
      puStack_1c034 = (undefined4 *)puStack_1c034[1]) {
    for (iStack_1c030 = FUN_004095b4(puStack_1c034); iStack_1c030 != 0;
        iStack_1c030 = FUN_00409588(iStack_1c030)) {
      uVar1 = *(uint *)(iStack_1c030 + -4);
      if (((uVar1 & 1) == 0) && (cStack_1c006 != '\0')) {
        if ((uVar1 & 4) == 0) {
          if (iStack_1c00c < 0x1000) {
            iStack_1c024 = (uVar1 & 0xfffffff0) - 4;
            cStack_1c007 = FUN_0040a65c(iStack_1c030,iStack_1c024);
            if ((cStack_1c005 == '\0') || (cStack_1c007 == '\0')) {
              cStack_1c005 = '\0';
            }
            else {
              cStack_1c005 = '\x01';
            }
            if (cStack_1c007 != '\x01') {
              aiStack_2003c[iStack_1c00c] = iStack_1c024;
              iStack_1c00c = iStack_1c00c + 1;
            }
          }
        }
        else {
          FUN_0040a6f0(iStack_1c030);
        }
      }
    }
    iStack_1c030 = 0;
  }
  if (cStack_1c006 != '\0') {
    for (puStack_1c010 = DAT_0078a878; puStack_1c010 != &DAT_0078a874;
        puStack_1c010 = (undefined4 *)puStack_1c010[1]) {
      if (iStack_1c00c < 0x1000) {
        iVar3 = (puStack_1c010[3] & 0xfffffff0) - 0x14;
        cStack_1c007 = FUN_0040a65c(puStack_1c010 + 4,iVar3);
        if ((cStack_1c005 == '\0') || (cStack_1c007 == '\0')) {
          cStack_1c005 = '\0';
        }
        else {
          cStack_1c005 = '\x01';
        }
        if (cStack_1c007 != '\x01') {
          aiStack_2003c[iStack_1c00c] = iVar3;
          iStack_1c00c = iStack_1c00c + 1;
        }
      }
    }
    if (cStack_1c005 == '\0') {
      cStack_1c015 = '\0';
      iStack_1c028 = 0;
      puStack_1c014 =
           (undefined1 *)
           FUN_00409160(s_This_application_has_leaked_memo_0040acb8,auStack_2803c,0x24);
      iStack_1c01c = 0x38;
      puStack_1c038 = &DAT_007750fa;
      piStack_1c03c = aiStack_1b808;
      do {
        iStack_1c02c = *puStack_1c038 - 4;
        cStack_1c016 = '\0';
        iVar3 = 0xff;
        piVar4 = piStack_1c03c;
        do {
          if (auStack_2083d < puStack_1c014) break;
          if (*piVar4 != 0) {
            if (cStack_1c015 == '\0') {
              puStack_1c014 =
                   (undefined1 *)
                   FUN_00409160(s_The_small_block_leaks_are__exclu_0040ace0,puStack_1c014,0x4d);
              cStack_1c015 = '\x01';
            }
            if (cStack_1c016 == '\0') {
              *puStack_1c014 = 0xd;
              puStack_1c014[1] = 10;
              puStack_1c014 = puStack_1c014 + 2;
              puStack_1c014 = (undefined1 *)FUN_00409044(iStack_1c028 + 1,puStack_1c014);
              *puStack_1c014 = 0x20;
              puStack_1c014[1] = 0x2d;
              puStack_1c014[2] = 0x20;
              puStack_1c014 = puStack_1c014 + 3;
              puStack_1c014 = (undefined1 *)FUN_00409044(iStack_1c02c,puStack_1c014);
              puStack_1c014 = (undefined1 *)FUN_00409160(s_bytes__0040ad30,puStack_1c014,8);
              cStack_1c016 = '\x01';
            }
            else {
              *puStack_1c014 = 0x2c;
              puStack_1c014[1] = 0x20;
              puStack_1c014 = puStack_1c014 + 2;
            }
            if (iVar3 == 0) {
              puStack_1c014 = (undefined1 *)FUN_00409160(s_Unknown_0040ad3c,puStack_1c014,7);
            }
            else if (iVar3 == 1) {
              puStack_1c014 = (undefined1 *)FUN_00409160(s_AnsiString_0040ad44,puStack_1c014,10);
            }
            else if (iVar3 == 2) {
              puStack_1c014 = (undefined1 *)FUN_00409160(s_UnicodeString_0040ad50,puStack_1c014,0xd)
              ;
            }
            else {
              puStack_1c014 = (undefined1 *)FUN_0040917c(piVar4[-1],puStack_1c014);
            }
            *puStack_1c014 = 0x20;
            puStack_1c014[1] = 0x78;
            puStack_1c014[2] = 0x20;
            puStack_1c014 = puStack_1c014 + 3;
            puStack_1c014 = (undefined1 *)FUN_00409044(*piVar4,puStack_1c014);
          }
          iVar3 = iVar3 + -1;
          piVar4 = piVar4 + -2;
        } while (iVar3 != -1);
        iStack_1c028 = iStack_1c02c;
        piStack_1c03c = piStack_1c03c + 0x200;
        puStack_1c038 = puStack_1c038 + 0x10;
        iStack_1c01c = iStack_1c01c + -1;
      } while (iStack_1c01c != 0);
      if (0 < iStack_1c00c) {
        if (cStack_1c015 != '\0') {
          *puStack_1c014 = 0xd;
          puStack_1c014[1] = 10;
          puStack_1c014[2] = 0xd;
          puStack_1c014[3] = 10;
          puStack_1c014 = puStack_1c014 + 4;
        }
        puStack_1c014 =
             (undefined1 *)
             FUN_00409160(s_The_sizes_of_leaked_medium_and_l_0040ad60,puStack_1c014,0x62);
        iStack_1c020 = 0;
        piVar4 = aiStack_2003c;
        iVar3 = iStack_1c00c;
        do {
          if (iStack_1c020 != 0) {
            *puStack_1c014 = 0x2c;
            puStack_1c014[1] = 0x20;
            puStack_1c014 = puStack_1c014 + 2;
          }
          puStack_1c014 = (undefined1 *)FUN_00409044(*piVar4,puStack_1c014);
          if (auStack_2083d < puStack_1c014) break;
          iStack_1c020 = iStack_1c020 + 1;
          piVar4 = piVar4 + 1;
          iVar3 = iVar3 + -1;
        } while (iVar3 != 0);
      }
      FUN_00409160(s_Note__To_obtain_a_log_file_conta_0040adc4,puStack_1c014,0xdd);
      FUN_00408e40(s_Memory_Leak_Detected_0040aea4,auStack_2843c);
      FUN_004093f0(auStack_2803c,auStack_2843c);
    }
  }
  return;
}

