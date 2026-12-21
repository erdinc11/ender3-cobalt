// Optional, read-only FAT16 card for the browser emulator. No device I/O.
// Boot, menu, pause, timer and progress are still executed by the same AVR hex.
// Only logical coordinates (G92) and dwell (G4) appear in the fixture.
window.attachPlotterCard = function (avr) {
  const names = ['ORBIT   GCO', 'SQUARE  GCO', 'LEAVES  GCO', 'ARCH    GCO'];
  const encoder = new TextEncoder();
  const files = names.map((_, id) => {
    const rows = ['M75'];
    for (let i=0; i<120; ++i) {
      const a=i*Math.PI/20;
      const x=Math.round(115+95*Math.cos(a));
      const y=Math.round(115+95*Math.sin(a*(id+1)));
      rows.push('G92 X'+x+' Y'+y, 'G4 P480');
    }
    return encoder.encode(rows.join('\n')+'\n');
  });
  const stride=8;
  const sectors=new Map();
  function block(n) {
    if (sectors.has(n)) return sectors.get(n);
    const b=new Uint8Array(512);
    const view=new DataView(b.buffer);
    const word=(pos,val)=>view.setUint16(pos,val,true);
    if (n===0) {
      b.set([235,60,144]);
      b.set(encoder.encode('MSDOS5.0'),3);
      word(11,512);
      b[13]=1; b[14]=1; b[16]=2;
      word(17,512); word(19,16384);
      b[21]=248; b[22]=64; b[24]=32; b[26]=64; b[36]=128; b[38]=41;
      b.set(encoder.encode('PLOTTER    FAT16   '),43);
      b[510]=85; b[511]=170;
    }
    else if (n===1 || n===65) {
      b.set([248,255,255,255]);
      files.forEach((data,i)=>{
        const count=Math.ceil(data.length/512);
        for(let j=0;j<count;++j){
          const id=2+i*stride+j;
          word(id*2,j===count-1 ? 65535 : id+1);
        }
      });
    }
    else if (n===129) {
      names.forEach((name,i)=>{
        const o=32*i;
        b.set(encoder.encode(name),o);
        b[o+11]=32;
        word(o+26,2+i*stride);
        view.setUint32(o+28,files[i].length,true);
      });
    }
    else if (n>=161 && n<161+files.length*stride) {
      const start=((n-161)%stride)*512;
      b.set(files[Math.floor((n-161)/stride)].subarray(start,start+512));
    }
    sectors.set(n,b);
    return b;
  }

  let cmd=[], replies=[], index=0;
  avr.spi.onByte = b => {
    let out=255;
    if (avr.cpu.data[34]&1) { cmd=[]; replies=[]; index=0; }
    else if (index<replies.length) out=replies[index++];
    else if (cmd.length || (b&192)===64) {
      cmd.push(b);
      if (cmd.length===6) {
        const address=new DataView(Uint8Array.from(cmd).buffer).getUint32(1);
        switch (cmd[0]&63) {
          case 0: replies=[1]; break;
          case 8: replies=[1,0,0,1,170]; break;
          case 58: replies=[0,192,255,128,0]; break;
          case 17: replies=[0,254,...block(address),255,255]; break;
          case 9: replies=[0,254,64,...Array(17).fill(0)]; break;
          case 41: case 55: replies=[0]; break;
          default: replies=[4];
        }
        cmd=[]; index=0;
      }
    }
    avr.spi.completeTransfer(out);
  };
};
