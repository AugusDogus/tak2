// ppcdiff-plain: off random body pointers alias each other (or sit at tiny addresses) so reads and writes of the two bodies overlap differently in the two versions; steered runs use separate bodies
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.05 PPC_AFTER=fn_8021D378:a2+0x14=0;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x3f800000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92500000=0x92600000,0x9250001c=0,0x92500010=0,0x92820014=0,0x92820034=0x92850000,0x92850023=0,0x92820088=0x3f800000,0x92820070=0x3f800000,0x92850008=0x3f800000,0x92600034=0x3f800000,0x92600038=0x40000000,0x9260003c=0x40400000,0x92600064=0x3f000000,0x92600068=0x3e800000,0x9260006c=0x3e000000,0x926002d4=0x411ccccd,0x9260036c=0x3e99999a,0x92700034=0x3f000000,0x92700038=0x3fc00000,0x9270003c=0x40200000,0x92700064=0x3f800000,0x92700068=0x0,0x9270006c=0xbf800000,0x92700070=0x3ecccccd,0x92700074=0x3f333333,0x92700078=0xbe99999a
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.05 PPC_AFTER=fn_8021D378:a2+0x14=0;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x3f800000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92500000=0x92600000,0x9250001c=0,0x92500010=2,0x92820014=0,0x92820034=0x92850000,0x92850023=0,0x92820088=0x3f800000,0x92820070=0x3f800000,0x92850008=0x3f800000,0x92600034=0x3f800000,0x92600038=0x40000000,0x9260003c=0x40400000,0x92600064=0x3f000000,0x92600068=0x3e800000,0x9260006c=0x3e000000,0x926002d4=0x411ccccd,0x9260036c=0x3e99999a,0x92700034=0x3f000000,0x92700038=0x3fc00000,0x9270003c=0x40200000,0x92700064=0x3f800000,0x92700068=0x0,0x9270006c=0xbf800000,0x92700070=0x3ecccccd,0x92700074=0x3f333333,0x92700078=0xbe99999a
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.05 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x3f800000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92500000=0x92600000,0x9250001c=0,0x92500010=2,0x92820014=0,0x92820034=0x92850000,0x92850023=0,0x92820088=0x3f800000,0x92820070=0x3f800000,0x92850008=0x3f800000,0x92600034=0x3f800000,0x92600038=0x40000000,0x9260003c=0x40400000,0x92600064=0x3f000000,0x92600068=0x3e800000,0x9260006c=0x3e000000,0x926002d4=0x411ccccd,0x9260036c=0x3e99999a,0x92700034=0x3f000000,0x92700038=0x3fc00000,0x9270003c=0x40200000,0x92700064=0x3f800000,0x92700068=0x0,0x9270006c=0xbf800000,0x92700070=0x3ecccccd,0x92700074=0x3f333333,0x92700078=0xbe99999a
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.05 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x3f800000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92500000=0x92600000,0x9250001c=0,0x92500010=2,0x92820014=1,0x92820034=0x92850000,0x92850023=0,0x92820088=0x3f800000,0x92820070=0x3f800000,0x92850008=0x3f800000,0x92600034=0x3f800000,0x92600038=0x40000000,0x9260003c=0x40400000,0x92600064=0x3f000000,0x92600068=0x3e800000,0x9260006c=0x3e000000,0x926002d4=0x411ccccd,0x9260036c=0x3e99999a,0x92700034=0x3f000000,0x92700038=0x3fc00000,0x9270003c=0x40200000,0x92700064=0x3f800000,0x92700068=0x0,0x9270006c=0xbf800000,0x92700070=0x3ecccccd,0x92700074=0x3f333333,0x92700078=0xbe99999a
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.05 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x3f800000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92500000=0x92600000,0x9250001c=0,0x92500010=2,0x92820014=4,0x92820034=0x92850000,0x92850023=0,0x92820088=0x3f800000,0x92820070=0x3f800000,0x92850008=0x3f800000,0x92600034=0x3f800000,0x92600038=0x40000000,0x9260003c=0x40400000,0x92600064=0x3f000000,0x92600068=0x3e800000,0x9260006c=0x3e000000,0x926002d4=0x411ccccd,0x9260036c=0x3e99999a,0x92700034=0x3f000000,0x92700038=0x3fc00000,0x9270003c=0x40200000,0x92700064=0x3f800000,0x92700068=0x0,0x9270006c=0xbf800000,0x92700070=0x3ecccccd,0x92700074=0x3f333333,0x92700078=0xbe99999a
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.05 PPC_AFTER=fn_8021D378:a2+0x14=0;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x3f800000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92500000=0x92600000,0x9250001c=0x92700000,0x92500010=0,0x92820014=0,0x92820034=0x92850000,0x92850023=0,0x92820088=0x3f800000,0x92820070=0x3f800000,0x92850008=0x3f800000,0x92600034=0x3f800000,0x92600038=0x40000000,0x9260003c=0x40400000,0x92600064=0x3f000000,0x92600068=0x3e800000,0x9260006c=0x3e000000,0x926002d4=0x411ccccd,0x9260036c=0x3e99999a,0x92700034=0x3f000000,0x92700038=0x3fc00000,0x9270003c=0x40200000,0x92700064=0x3f800000,0x92700068=0x0,0x9270006c=0xbf800000,0x92700070=0x3ecccccd,0x92700074=0x3f333333,0x92700078=0xbe99999a
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.05 PPC_AFTER=fn_8021D378:a2+0x14=0;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x3f800000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92500000=0x92600000,0x9250001c=0x92700000,0x92500010=2,0x92820014=0,0x92820034=0x92850000,0x92850023=0,0x92820088=0x3f800000,0x92820070=0x3f800000,0x92850008=0x3f800000,0x92600034=0x3f800000,0x92600038=0x40000000,0x9260003c=0x40400000,0x92600064=0x3f000000,0x92600068=0x3e800000,0x9260006c=0x3e000000,0x926002d4=0x411ccccd,0x9260036c=0x3e99999a,0x92700034=0x3f000000,0x92700038=0x3fc00000,0x9270003c=0x40200000,0x92700064=0x3f800000,0x92700068=0x0,0x9270006c=0xbf800000,0x92700070=0x3ecccccd,0x92700074=0x3f333333,0x92700078=0xbe99999a
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.05 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x3f800000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92500000=0x92600000,0x9250001c=0x92700000,0x92500010=2,0x92820014=0,0x92820034=0x92850000,0x92850023=0,0x92820088=0x3f800000,0x92820070=0x3f800000,0x92850008=0x3f800000,0x92600034=0x3f800000,0x92600038=0x40000000,0x9260003c=0x40400000,0x92600064=0x3f000000,0x92600068=0x3e800000,0x9260006c=0x3e000000,0x926002d4=0x411ccccd,0x9260036c=0x3e99999a,0x92700034=0x3f000000,0x92700038=0x3fc00000,0x9270003c=0x40200000,0x92700064=0x3f800000,0x92700068=0x0,0x9270006c=0xbf800000,0x92700070=0x3ecccccd,0x92700074=0x3f333333,0x92700078=0xbe99999a
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.05 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x3f800000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92500000=0x92600000,0x9250001c=0x92700000,0x92500010=2,0x92820014=1,0x92820034=0x92850000,0x92850023=0,0x92820088=0x3f800000,0x92820070=0x3f800000,0x92850008=0x3f800000,0x92600034=0x3f800000,0x92600038=0x40000000,0x9260003c=0x40400000,0x92600064=0x3f000000,0x92600068=0x3e800000,0x9260006c=0x3e000000,0x926002d4=0x411ccccd,0x9260036c=0x3e99999a,0x92700034=0x3f000000,0x92700038=0x3fc00000,0x9270003c=0x40200000,0x92700064=0x3f800000,0x92700068=0x0,0x9270006c=0xbf800000,0x92700070=0x3ecccccd,0x92700074=0x3f333333,0x92700078=0xbe99999a
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.05 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x3f800000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92500000=0x92600000,0x9250001c=0x92700000,0x92500010=2,0x92820014=4,0x92820034=0x92850000,0x92850023=0,0x92820088=0x3f800000,0x92820070=0x3f800000,0x92850008=0x3f800000,0x92600034=0x3f800000,0x92600038=0x40000000,0x9260003c=0x40400000,0x92600064=0x3f000000,0x92600068=0x3e800000,0x9260006c=0x3e000000,0x926002d4=0x411ccccd,0x9260036c=0x3e99999a,0x92700034=0x3f000000,0x92700038=0x3fc00000,0x9270003c=0x40200000,0x92700064=0x3f800000,0x92700068=0x0,0x9270006c=0xbf800000,0x92700070=0x3ecccccd,0x92700074=0x3f333333,0x92700078=0xbe99999a
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.0 PPC_AFTER=fn_8021D378:a2+0x14=0;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x3f800000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92500000=0x92600000,0x9250001c=0x92700000,0x92500010=0,0x92820014=0,0x92820034=0x92850000,0x92850023=0,0x92820088=0x3f800000,0x92820070=0x3f800000,0x92850008=0x3f800000,0x92600034=0x3f800000,0x92600038=0x40000000,0x9260003c=0x40400000,0x92600064=0x3f000000,0x92600068=0x3e800000,0x9260006c=0x3e000000,0x926002d4=0x411ccccd,0x9260036c=0x3e99999a,0x92700034=0x3f000000,0x92700038=0x3fc00000,0x9270003c=0x40200000,0x92700064=0x3f800000,0x92700068=0x0,0x9270006c=0xbf800000,0x92700070=0x3ecccccd,0x92700074=0x3f333333,0x92700078=0xbe99999a
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.0 PPC_AFTER=fn_8021D378:a2+0x14=0;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x3f800000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92500000=0x92600000,0x9250001c=0x92700000,0x92500010=2,0x92820014=0,0x92820034=0x92850000,0x92850023=0,0x92820088=0x3f800000,0x92820070=0x3f800000,0x92850008=0x3f800000,0x92600034=0x3f800000,0x92600038=0x40000000,0x9260003c=0x40400000,0x92600064=0x3f000000,0x92600068=0x3e800000,0x9260006c=0x3e000000,0x926002d4=0x411ccccd,0x9260036c=0x3e99999a,0x92700034=0x3f000000,0x92700038=0x3fc00000,0x9270003c=0x40200000,0x92700064=0x3f800000,0x92700068=0x0,0x9270006c=0xbf800000,0x92700070=0x3ecccccd,0x92700074=0x3f333333,0x92700078=0xbe99999a
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.0 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x3f800000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92500000=0x92600000,0x9250001c=0x92700000,0x92500010=2,0x92820014=0,0x92820034=0x92850000,0x92850023=0,0x92820088=0x3f800000,0x92820070=0x3f800000,0x92850008=0x3f800000,0x92600034=0x3f800000,0x92600038=0x40000000,0x9260003c=0x40400000,0x92600064=0x3f000000,0x92600068=0x3e800000,0x9260006c=0x3e000000,0x926002d4=0x411ccccd,0x9260036c=0x3e99999a,0x92700034=0x3f000000,0x92700038=0x3fc00000,0x9270003c=0x40200000,0x92700064=0x3f800000,0x92700068=0x0,0x9270006c=0xbf800000,0x92700070=0x3ecccccd,0x92700074=0x3f333333,0x92700078=0xbe99999a
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.0 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x3f800000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92500000=0x92600000,0x9250001c=0x92700000,0x92500010=2,0x92820014=1,0x92820034=0x92850000,0x92850023=0,0x92820088=0x3f800000,0x92820070=0x3f800000,0x92850008=0x3f800000,0x92600034=0x3f800000,0x92600038=0x40000000,0x9260003c=0x40400000,0x92600064=0x3f000000,0x92600068=0x3e800000,0x9260006c=0x3e000000,0x926002d4=0x411ccccd,0x9260036c=0x3e99999a,0x92700034=0x3f000000,0x92700038=0x3fc00000,0x9270003c=0x40200000,0x92700064=0x3f800000,0x92700068=0x0,0x9270006c=0xbf800000,0x92700070=0x3ecccccd,0x92700074=0x3f333333,0x92700078=0xbe99999a
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=0.0 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x3f800000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92500000=0x92600000,0x9250001c=0x92700000,0x92500010=2,0x92820014=4,0x92820034=0x92850000,0x92850023=0,0x92820088=0x3f800000,0x92820070=0x3f800000,0x92850008=0x3f800000,0x92600034=0x3f800000,0x92600038=0x40000000,0x9260003c=0x40400000,0x92600064=0x3f000000,0x92600068=0x3e800000,0x9260006c=0x3e000000,0x926002d4=0x411ccccd,0x9260036c=0x3e99999a,0x92700034=0x3f000000,0x92700038=0x3fc00000,0x9270003c=0x40200000,0x92700064=0x3f800000,0x92700068=0x0,0x9270006c=0xbf800000,0x92700070=0x3ecccccd,0x92700074=0x3f333333,0x92700078=0xbe99999a
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
#ifdef TAK2_HOST
typedef __SIZE_TYPE__ SizeT;
#else
typedef unsigned SizeT;
#endif
struct Pool;
struct Mark;
struct Chunk {
    GP(Pool) pool;
    S32 prev, self, end;
    Chunk() {}
    virtual ~Chunk();
};
extern "C" Chunk* fn_80181434(Chunk*, Pool*);   // constructor of the marker node
struct Pool {
    GP(char) base;
    S32 f4;
    S32 size;
    S32 top;
    S32 last;
    S32 limit;
    char pad[0x30 - 0x18];
    GP(Mark) marks;
    void* Alloc(unsigned n)
    {
        if ((unsigned)(top + n) >= (unsigned)limit) return 0;
        Chunk* p = (Chunk*)(base + top);
        p->prev = last;
        last = top;
        top = last + n;
        p->self = top;
        p->end = top;
        return p;
    }
    void Free(Chunk* n)
    {
        if (n->end == top) {
            last = n->prev;
            if (last == -1) {
                top = 0;
            } else {
                Chunk* p = (Chunk*)(base + last);
                top = p->end;
                p->self = top;
            }
        } else {
            ((Chunk*)(base + n->self))->prev = n->prev;
            if (n->prev != -1) ((Chunk*)(base + n->prev))->self = n->self;
        }
    }
    void Rewind();
};
struct Mark {
    GP(Chunk) node;
    GP(Mark) prev;
    GP(Mark) next;
    S32 top;
    S32 last;
    void Clear()
    {
        node = 0;
        prev = 0;
        next = 0;
        top = 0;
        last = -1;
    }
    Mark() { Clear(); }
    void Release()
    {
        if (node) {
            Pool* p = node->pool;
            if (this == p->marks) p->marks = prev;
            prev->next = next;
            if (next) next->prev = prev;
            node->~Chunk();
            p->Free(node);
            Clear();
        }
    }
    void Set(Pool* p)
    {
        Release();
        int off = p->top;
        Chunk* n = (Chunk*)p->Alloc(sizeof(Chunk));
        if (n) {
            fn_80181434(n, p);
            node = n;
            prev = p->marks;
            next = 0;
            top = p->top;
            last = off;
            p->marks->next = this;
            p->marks = this;
        }
    }
};
inline void Pool::Rewind()
{
    top = marks->top;
    last = marks->last;
    limit = size;
}
// Collision query classes: CStageEntity <- CQuery <- CQuerySeg (segment). Vtable pointers are plain members here.
struct Obj;
struct Id16 { S32 w[4]; };
struct Flags { U32 v; Flags() {} Flags(const Flags& o) : v(o.v) {}
    Flags& operator=(const Flags& o) { v = o.v; return *this; }
    void operator|=(const Flags& o) { v |= o.v; }
    Flags operator|(const Flags& o) const { Flags r(*this); r.v |= o.v; return r; } };
struct Prim;
struct Ray;
static inline void ZeroVec(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
extern "C" {
extern Id16 lbl_803C5C9C;
extern Flags lbl_80405BBC, lbl_80405BEC, lbl_80405BC8, lbl_80405BD8, lbl_80405BDC;
extern const U32 lbl_80406FAC, lbl_80406FB4, lbl_80406FBC, lbl_80406FC0, lbl_80406FC4, lbl_80406FCC, lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
extern char lbl_80381640[], lbl_8037FC10[], lbl_80384B70[], lbl_80344E68[], lbl_80344E50[];
extern GP(Pool) lbl_80405754;                 // shape pool
extern F32 lbl_80406F68, lbl_80406F6C, lbl_80406F8C;   // pi, 2 pi, radians to degrees
}
struct StageEntity {
    Id16 id;
    Flags f10, f14, f18, f1c, f20;
    S32 f24;
    GP(Obj) f28;
    GP(void) f2c;
    GP(char) vt;
    StageEntity(const Id16& i) {
        vt = lbl_80381640;
        id = i;
        f10 = lbl_80405BBC;
        f14 = lbl_80405BEC;
        f18 = lbl_80405BBC;
        f1c = lbl_80405BBC;
        f20 = lbl_80405BBC;
        f24 = 1;
        f28 = 0;
        f2c = 0;
    }
};
struct Filter {
    GP(char) vt;
    GP(Ray) ray;
    Filter() { vt = lbl_80344E68; ray = 0; }
    void SetRay(Ray* r) { ray = r; }
};
struct Targets : Chunk {
    char p14[4];
    S32 count; S32 f1c; GP(GP(Obj)) ids;
};
extern "C" Targets* fn_8021E898(Pool*, ...);     // array of the objects in the list, up to the first 0
struct Query;
struct QueryVt : StageEntity {
    QueryVt(const Id16& i) : StageEntity(i) { vt = lbl_8037FC10; }
};
struct Query : QueryVt {
    S32 f34;
    Filter filter;
    GP(Targets) targets;
    S32 owns;
    Mark mark;
    Query(const Id16& i) : QueryVt(i) {
        f10 |= lbl_80405BC8;
        targets = 0;
        owns = 0;
        f24 = 1;
        f28 = 0;
        f34 = 0;
    }
    void SetTargets() {
        if (targets == 0) {
            f24 = 0;
            f28 = 0;
            return;
        }
        int n = targets->count;
        if (n > 1) {
            f24 = 1;
        } else {
            f24 = 0;
            if (n == 1) f28 = targets->ids[0];
            else f28 = 0;
        }
    }
    void FreeTargets() {
        if (owns) {
            mark.Release();
            if (targets) {
                Targets* t = targets;
                if (t->pool) {
                    t->~Targets();
                    t->pool->Free(t);
                } else
                    delete t;
            }
        }
    }
    void SetTarget(Obj* o) {
        FreeTargets();
        if (f34) {
            f28 = o;
            f24 = 0;
        }
        if (!o) {
            targets = 0;
            owns = 0;
        } else {
            targets = fn_8021E898(lbl_80405754, o, 0);
            Pool* p = lbl_80405754;
            owns = 1;
            mark.Set(p);
        }
    }
};
struct Bits {
    U32 v;
    Bits() {}
    void Set(U32 x, U32 mask) { v = (v & ~mask) | (x & mask); }
    static U32 Mix(U32 f, U32 x, U32 mask) { return (f & ~mask) | (x & mask); }
};
struct Ray {
    S32 type;
    Vec3f start, dir;
    Bits flags;
    F32 t0, t1, t;
    GP(Prim) prim;
    S32 f30;
    Ray() {
        type = 1;
        ZeroVec(start);
        dir.Set(1.0f, 0.0f, 0.0f);
        t0 = 0.0f;
        t1 = 1.0f;
        U32 f = 0;
        f = Bits::Mix(f, lbl_80406FBC, lbl_80406FD4);
        f = Bits::Mix(f, lbl_80406FAC, lbl_80406FD0);
        f = Bits::Mix(f, lbl_80406FC0, lbl_80406FD8);
        flags.v = f;
        f30 = 0;
    }
    void SetSeg(const Vec3f& a, const Vec3f& b) { start = a; dir = b - a; }
    void SetKind(U32 k) { flags.v = (flags.v & ~lbl_80406FD4) | (k & lbl_80406FD4); }
    void SetMode(U32 k) { flags.v = (flags.v & ~lbl_80406FD8) | (k & lbl_80406FD8); }
    Vec3f& Start() { return start; }
};
struct SegQueryVt : Query {
    SegQueryVt(const Id16& i) : Query(i) { vt = lbl_80384B70; }
};
struct SegQuery : SegQueryVt {
    Ray ray;
    Ray& GetRay() { return ray; }
    SegQuery(const Id16& i = lbl_803C5C9C) : SegQueryVt(i) {
        f24 = 0;
        f34 = 1;
        f2c = &ray;
        filter.SetRay(&ray);
        SetTargets();
    }
    void Destroy(int) asm("fn_8002E9AC");         // destructor
};
struct Result {
    GP(Pool) pool;
    S32 prev, self, end;
    GP(void) vt;
    GP(char) hits;
    void* operator new(SizeT n) { return ::operator new(n); }
    void* operator new(SizeT n, Pool* p) throw() { return p->Alloc(n); }
    Result(Pool* p) { vt = lbl_80344E50; pool = p; hits = 0; }
};
static inline Result* NewResult(Pool* p) { if (p) return new (p) Result(p); return new Result(p); }
static inline void Dtor(Result* n, int f) { PORT_FNAT(void, (void*, int), n->vt, 0xc)((char*)n + PORT_F(S16, n->vt, 8), f); }
static inline void Delete(Result* n)
{
    if (n->pool) {
        Dtor(n, 2);
        n->pool->Free((Chunk*)n);
    } else
        Dtor(n, 3);
}

struct Index24 { U8 b[3]; int Get() const { return b[0] | (b[1] << 8) | (b[2] << 16); } };
static inline Vec3f operator-(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
struct Tri {
    char p0[4];
    U16 mat;
    U8 surf;
    char p7;
    Vec3f normal;
    char p14[0x1f - 0x14];
    U8 table;
    Index24 color;
    U8 shade;
    Vec3f Normal() const { return normal; }
    int HasColor() const { int r = 1; if (shade == 0) r = 0; return r; }
    Vec3f Color() const;
    float Shade() const { return (float)(shade - 1) * (1.0f / 254.0f); }
};
extern "C" GP(Vec3f) lbl_803A85F4[];           // vertex colour tables
inline Vec3f Tri::Color() const { return lbl_803A85F4[table][color.Get()]; }
struct TriHit { GP(Tri) tri; Vec3f pos; };
struct Surface { char p0[0x58]; U16 mat; U8 surf; };
struct Prim {
    char p0[0x14];
    S32 type;
    char p18[4];
    GP(Surface) surface;
    char p20[0x34 - 0x20];
    TriHit tri;
    char p44[0x64 - 0x44];
    Vec3f pos4, nrm4;
    Vec3f pos1, nrm1;
    TriHit* GetTri() { TriHit* r = &tri; if (!tri.tri) r = 0; return r; }
};
struct TypeId { U32 value, mask; };
struct SurfMap {
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4();
    virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9();
    virtual void S10();
    virtual int Find(const Vec3f& p, const Vec3f& dir, int);
};
struct ObjInfo { U16 f0, flags; };
struct Obj {
    U32 type; char p4[0x80 - 4];
    GP(ObjInfo) info;
    char p84[0x98 - 0x84];
    GP(SurfMap) surfaces;
    char p9c[0x1fc - 0x9c];
    S32 kind;
    char p200[0x2a0 - 0x200];
    Vec3f f2a0;
};
extern "C" TypeId lbl_803C5C6C[], lbl_803C5CFC[], lbl_803C5D1C[];
static inline bool IsType(Obj* o, TypeId* t) { return (o->type & t->mask) == t->value; }
struct Touch { char p0[0x1c]; GP(Prim) prim; char p20[8]; GP(Touch) next; bool Is(Prim* p) const { return prim == p; } };
struct Hit { char p0[0x18]; GP(Obj) obj; GP(Touch) touches; char p20[8]; GP(Hit) next;
};
struct HitRec {
    GP(Obj) obj;
    GP(Obj) sub;
    Vec3f pos, nrm;
    S16 mat;
    U8 surf;
    F32 t;
    GP(Prim) prim;
    GP(Hit) owner;
    S32 hasCol;
    F32 shade;
    Vec3f col;
    HitRec() { sub = 0; }
    Vec3f& Col() { return col; }
    Vec3f& Nrm() { return nrm; }
    static Hit* FindOwner(Result* n, const Ray& r) {
        for (Hit* x = (Hit*)(void*)n->hits; x; x = x->next)
            for (Touch* y = x->touches; y; y = y->next)
                if (y->prim == r.prim) return x;
        return 0;
    }
    int Fill(Ray& r, Result* n) {
        if (!n) { sub = 0; return 0; }
        U32 mode = r.flags.v & lbl_80406FD8;
        if (mode == lbl_80406FCC) {
            int any = 1;
            sub = 0;
            if (!r.prim) any = 0;
            return any;
        }
        if (mode == lbl_80406FC0) {
            sub = 0;
            return 1;
        }
        if (!r.prim) { sub = 0; return 0; }
        owner = FindOwner(n, r);
        obj = owner->obj;
        t = r.t;
        prim = r.prim;
        Prim* p = prim;
        switch (p->type) {
        case 0: {
            TriHit* m = p->GetTri();
            sub = 0;
            pos = m->pos;
            nrm = m->tri->Normal();
            mat = m->tri->mat;
            surf = m->tri->surf;
            if (m->tri->HasColor()) {
                hasCol = 1;
                col = m->tri->Color();
                shade = m->tri->Shade();
            } else {
                ZeroVec(Col());
                shade = 0.0f;
                hasCol = 0;
            }
            break;
        }
        case 1:
            pos = p->pos1;
            nrm = p->nrm1;
            if (IsType(obj, lbl_803C5C6C)) {
                Surface* s = p->surface;
                sub = 0;
                mat = s->mat;
                surf = s->surf;
            } else if (IsType(obj, lbl_803C5CFC)) {
                sub = obj;
                mat = -1;
                SurfMap* sm = sub->surfaces;
                if (!sm) surf = 0xff;
                else surf = sm->Find(pos, -Nrm(), -1);
            } else {
                sub = 0;
                mat = -1;
                surf = 0xff;
            }
            break;
        case 4:
            pos = p->pos4;
            nrm = p->nrm4;
            sub = 0;
            mat = -1;
            surf = 0xff;
            break;
        }
        return 1;
    }
};
struct Engine;
extern "C" {
extern GP(Engine) lbl_80405750;
float fn_8018D424(float);                      // sinf
float fn_8018D25C(float);                      // cosf
float fn_8018C24C(float y, float x);           // atan2f
void fn_8021D378(Engine*, Result*, Pool*, Query*);
}
struct Engine {
    S32 f0;
    Pool pool;
    Result* Find(Query* q)
    {
        Pool* p = &pool;
        Result* n = NewResult(p);
        if (!n) return 0;
        fn_8021D378(this, n, p, q);
        if (!n->hits) {
            Delete(n);
            n = 0;
        }
        return n;
    }
};
static inline int Cast(SegQuery& q, HitRec& h) { return h.Fill(q.GetRay(), lbl_80405750->Find(&q)); }
struct M33 : Mtx33 {
    void SetEuler(const Vec3f& a)
    {
        float x = a.x;
        float sa = fn_8018D424(x), ca = fn_8018D25C(x);
        float y = a.y;
        float sb = fn_8018D424(y), cb = fn_8018D25C(y);
        float z = a.z;
        float sc = fn_8018D424(z), cc = fn_8018D25C(z);
        m[0] = cb * cc;
        m[1] = sc;
        m[2] = -sb * cc;
        m[3] = -ca * cb * sc + sa * sb;
        m[4] = ca * cc;
        m[5] = ca * sb * sc + sa * cb;
        m[6] = sa * cb * sc + ca * sb;
        m[7] = -sa * cc;
        m[8] = -sa * sb * sc + ca * cb;
    }
};
struct Body {
    char p0[0x34];
    Vec3f pos;
    M33 rot;
    Vec3f vel;
    Vec3f spin;
    char p7c[0x2d4 - 0x7c];
    F32 gravity;
    char p2d8[0x36c - 0x2d8];
    F32 yaw;
    Vec3f& Pos() { return pos; }
    Vec3f& Vel() { return vel; }
};
struct Mover {
    GP(Body) body;
    char p4[0x10 - 4];
    U32 flags;
    char p14[0x1c - 0x14];
    GP(Body) base;
};
static inline float Abs(float a) { return __builtin_fabsf(a); }

// Step p->body by dt: when it stands on a spinning body (p->base), rotate its offset around that body, derive its
// velocity from the displacement and turn its yaw matrix. With flag 2 a segment is cast straight down and, without
// ground, the fall is integrated with damping and gravity.
extern "C" void fn_8012465C(Mover* p, float dt)
{
    Vec3f w, d, r, e, v;
    M33 R;
    if (!(Abs(dt) < 0.0000001f) && p->base) {
        w = p->base->spin;
        R.SetEuler(w * dt);
        d = p->body->pos - p->base->Pos();
        r = d * R;
        e = r - d;
        v = p->base->vel;
        p->body->vel = e * (1.0f / dt) + v;
        p->body->pos += p->body->vel * dt;
        Vec3f a;
        a.x = 0.0f;
        a.y = 0.0f;
        a.z = 0.0f;
        p->body->yaw += w.Ref().y * dt;
        a.y = p->body->yaw;
        p->body->rot.SetEuler(a);
    } else {
        ZeroVec(p->body->vel);
    }
    if (p->flags & 2) {
        SegQuery q;
        HitRec h;
        Vec3f a, b;
        b = p->body->pos;
        a = b;
        a.y += 0.25f;
        b.y -= 0.1f;
        q.SetTarget((Obj*)(void*)(Body*)p->body);
        q.GetRay().SetSeg(a, b);
        lbl_80405750->pool.Rewind();
        if (!Cast(q, h)) {
            p->body->pos.x += p->body->vel.x * dt;
            p->body->Pos().z += p->body->vel.z * dt;
            p->body->vel.x *= 0.98f;
            p->body->Vel().z *= 0.98f;
            p->body->Vel().y -= p->body->gravity * dt;
            p->body->Pos().y += p->body->vel.y * dt;
        }
        q.Destroy(2);
    }
}
